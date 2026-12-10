// 在 CPH 的 Competitive Companion 處理流程中注入 hook：
//   1. 用 .vscode/cph/route.js 決定存檔路徑（自動建資料夾）
//   2. 新檔自動帶入 route.js 指定的 snippet
// 並讓 .prob 不綁定電腦的使用者路徑（多台電腦共用同一個 repo）：
//   3. .prob 一律存在 workspace 根目錄的 .cph/，忽略 cph.general.saveLocation
//   4. 檔名 hash 改用相對於 workspace 的路徑，srcPath 存相對路徑、讀取時換回當前絕對路徑
// 用法：每台電腦第一次執行 node .vscode/cph/patch.js，會 patch CPH 並安裝 .vscode/cph/autopatch。
//   之後 autopatch 每次開 VS Code（以及 CPH 更新時）都會自動跑 patch()，不用再手動執行。
//   autopatch/package.json 的 version 改了才需要再跑一次這個指令來重新安裝。
const fs = require("fs");
const path = require("path");
const os = require("os");

const MARK = "/*cph-route-patch*/";
const extRoot = path.join(os.homedir(), ".vscode", "extensions");

const ROUTE = 'd.default.join(r,".vscode","cph","route.js")';

// 保存改名前的原始題名（CPH 會把 e.name 改掉，例如 Kattis 會換成題目 id）
const RAW_FROM = 'try{a=new URL(e.url)}catch(e){return globalThis.logger.error(e),null}';
const RAW_TO = MARK + 'var __cphRaw=e.name;' + RAW_FROM;

const PATH_FROM = "v=d.default.join(r,s);";
const PATH_TO = MARK + `v=(()=>{try{
const h=${ROUTE};
if(!f.existsSync(h))return d.default.join(r,s);
delete require.cache[require.resolve(h)];
const rel=require(h)(Object.assign({},e,{name:__cphRaw}),d.default.extname(s).slice(1));
if(!rel)return d.default.join(r,s);
const p=d.default.join(r,rel);
f.mkdirSync(d.default.dirname(p),{recursive:!0});
return p}catch(x){globalThis.logger.error("cph-route",x);return d.default.join(r,s)}})();
var __cphNew=!f.existsSync(v);`.replace(/\n/g, "");

const SNIP_FROM = 'if(-1!==w){const e=m.positionAt(w)';
const SNIP_TO = MARK + `if(__cphNew&&""===m.getText())try{
const h=${ROUTE},R=f.existsSync(h)?require(h):null;
const sn=R&&R.snippet&&R.snippet(Object.assign({},e,{name:__cphRaw}),d.default.relative(r,v).split(d.default.sep).join("/"));
sn&&(await b.insertSnippet(new l.SnippetString(sn)),await m.save())
}catch(x){globalThis.logger.error("cph-snippet",x)}` .replace(/\n/g, "") + SNIP_FROM;

// saveLocation 一律回傳 workspace 根目錄下的 .cph（設定值是絕對路徑，換電腦就失效）
const PREF_FROM = 't.getSaveLocationPref=()=>{const e=g("general.saveLocation");';
const PREF_TO = MARK + 't.getSaveLocationPref=()=>{const __w=d.workspace.workspaceFolders;if(__w&&__w.length){const __p=require("path").join(__w[0].uri.fsPath,".cph");require("fs").mkdirSync(__p,{recursive:!0});return __p}const e=g("general.saveLocation");';

// 相對於 workspace 的路徑（統一用 /）；不在 workspace 內就維持絕對路徑
const REL_FROM = 's=r(n(6113));t.getProbSaveLocation=e=>{';
const REL_TO = 's=r(n(6113));' + MARK + 'const __cphRel=e=>{const w=n(9496).workspace.workspaceFolders;if(!w||!w.length)return e;const p=i.default.relative(w[0].uri.fsPath,e);return p.startsWith("..")||i.default.isAbsolute(p)?e:p.split(i.default.sep).join("/")};t.getProbSaveLocation=e=>{';

const HASH_FROM = '.update(e).digest("hex").substr(0)}.prob`';
const HASH_TO = '.update(__cphRel(e)).digest("hex").substr(0)}.prob`';

// 寫入存相對路徑，三個讀取點都換回當前的絕對路徑
const SAVE_FROM = 'o.default.writeFileSync(u,JSON.stringify(n))';
const SAVE_TO = 'o.default.writeFileSync(u,JSON.stringify(Object.assign({},n,{srcPath:__cphRel(e)})))';

const GET_FROM = 'return r=o.default.readFileSync(n).toString(),JSON.parse(r)}catch(e){return null}}';
const GET_TO = 'return r=o.default.readFileSync(n).toString(),Object.assign(JSON.parse(r),{srcPath:e})}catch(e){return null}}';

const DOC_FROM = 'return(0,u.existsSync)(n)?JSON.parse((0,u.readFileSync)(n).toString()):void 0';
const DOC_TO = 'return(0,u.existsSync)(n)?Object.assign(JSON.parse((0,u.readFileSync)(n).toString()),{srcPath:t}):void 0';

const CLOSE_FROM = 'const r=JSON.parse((0,u.readFileSync)(n).toString());(0,c.getJudgeViewProvider)().problemPath===r.srcPath';
const CLOSE_TO = 'const r=Object.assign(JSON.parse((0,u.readFileSync)(n).toString()),{srcPath:t});(0,c.getJudgeViewProvider)().problemPath===r.srcPath';

const PATCHES = [
    [RAW_FROM, RAW_TO], [PATH_FROM, PATH_TO], [SNIP_FROM, SNIP_TO],
    [PREF_FROM, PREF_TO], [REL_FROM, REL_TO], [HASH_FROM, HASH_TO],
    [SAVE_FROM, SAVE_TO], [GET_FROM, GET_TO], [DOC_FROM, DOC_TO], [CLOSE_FROM, CLOSE_TO],
];

// 可重複執行：已是最新 patch 的不會重寫。回傳 { changed: 有改寫的 extension.js 路徑, failed: 錯誤訊息 }
function patch() {
    const res = { changed: [], failed: [] };
    let obsolete = {};
    try { obsolete = JSON.parse(fs.readFileSync(path.join(extRoot, ".obsolete"), "utf8")); } catch {}
    const dirs = fs.existsSync(extRoot)
        ? fs.readdirSync(extRoot).filter((d) => d.startsWith("divyanshuagrawal.competitive-programming-helper-") && !obsolete[d])
        : [];
    if (dirs.length === 0) res.failed.push("找不到 CPH extension");

    for (const d of dirs) {
        try {
            const file = path.join(extRoot, d, "dist", "extension.js");
            const orig = file + ".orig";
            if (!fs.existsSync(file)) continue;
            // 一律從原始檔重新 patch，patch.js 更新後重跑即可套用新版
            let src = fs.readFileSync(fs.existsSync(orig) ? orig : file, "utf8");
            if (src.includes(MARK)) {
                res.failed.push(`${d}：原始檔已含 patch 且沒有 .orig 備份`);
                continue;
            }
            if (PATCHES.some(([a]) => src.split(a).length !== 2)) {
                res.failed.push(`${d}：找不到注入點（CPH 版本變動，需要更新 patch.js）`);
                continue;
            }
            for (const [a, b] of PATCHES) src = src.replace(a, () => b);
            if (fs.readFileSync(file, "utf8") === src) continue;
            if (!fs.existsSync(orig)) fs.copyFileSync(file, orig);
            fs.writeFileSync(file, src);
            res.changed.push(file);
        } catch (e) {
            res.failed.push(`${d}：${e.message}`);
        }
    }
    return res;
}
module.exports = { patch };

// ---- 自動 patch 用的本地 extension（.vscode/cph/autopatch），打包成 vsix 後用 code CLI 安裝 ----

const AUTO_DIR = path.join(__dirname, "autopatch");

// 不壓縮的 zip（vsix 就是 zip），避免依賴外部套件
function zip(entries) {
    const table = Array.from({ length: 256 }, (_, n) => {
        let c = n;
        for (let k = 0; k < 8; k++) c = c & 1 ? 0xedb88320 ^ (c >>> 1) : c >>> 1;
        return c >>> 0;
    });
    const crc32 = (buf) => {
        let c = 0xffffffff;
        for (const x of buf) c = table[(c ^ x) & 0xff] ^ (c >>> 8);
        return (c ^ 0xffffffff) >>> 0;
    };
    const parts = [], central = [];
    let offset = 0;
    for (const { name, data } of entries) {
        const n = Buffer.from(name, "utf8"), crc = crc32(data);
        const local = Buffer.alloc(30);
        local.writeUInt32LE(0x04034b50, 0);
        local.writeUInt16LE(20, 4);
        local.writeUInt16LE(0x0800, 6);
        local.writeUInt16LE(0x21, 12);
        local.writeUInt32LE(crc, 14);
        local.writeUInt32LE(data.length, 18);
        local.writeUInt32LE(data.length, 22);
        local.writeUInt16LE(n.length, 26);
        const cen = Buffer.alloc(46);
        cen.writeUInt32LE(0x02014b50, 0);
        cen.writeUInt16LE(20, 4);
        cen.writeUInt16LE(20, 6);
        cen.writeUInt16LE(0x0800, 8);
        cen.writeUInt16LE(0x21, 14);
        cen.writeUInt32LE(crc, 16);
        cen.writeUInt32LE(data.length, 20);
        cen.writeUInt32LE(data.length, 24);
        cen.writeUInt16LE(n.length, 28);
        cen.writeUInt32LE(offset, 42);
        parts.push(local, n, data);
        central.push(cen, n);
        offset += 30 + n.length + data.length;
    }
    const cd = Buffer.concat(central), end = Buffer.alloc(22);
    end.writeUInt32LE(0x06054b50, 0);
    end.writeUInt16LE(entries.length, 8);
    end.writeUInt16LE(entries.length, 10);
    end.writeUInt32LE(cd.length, 12);
    end.writeUInt32LE(offset, 16);
    return Buffer.concat([...parts, cd, end]);
}

function buildVsix(pkg) {
    const xml = (s) => Buffer.from(`<?xml version="1.0" encoding="utf-8"?>\n${s}`);
    return zip([
        { name: "[Content_Types].xml", data: xml('<Types xmlns="http://schemas.openxmlformats.org/package/2006/content-types"><Default Extension=".json" ContentType="application/json"/><Default Extension=".js" ContentType="application/javascript"/><Default Extension=".vsixmanifest" ContentType="text/xml"/></Types>') },
        { name: "extension.vsixmanifest", data: xml(`<PackageManifest Version="2.0.0" xmlns="http://schemas.microsoft.com/developer/vsx-schema/2011" xmlns:d="http://schemas.microsoft.com/developer/vsx-schema-design/2011"><Metadata><Identity Language="en-US" Id="${pkg.name}" Version="${pkg.version}" Publisher="${pkg.publisher}"/><DisplayName>${pkg.displayName}</DisplayName><Description xml:space="preserve">${pkg.description}</Description><Categories>Other</Categories><GalleryFlags>Public</GalleryFlags><Properties><Property Id="Microsoft.VisualStudio.Code.Engine" Value="${pkg.engines.vscode}"/></Properties></Metadata><Installation><InstallationTarget Id="Microsoft.VisualStudio.Code"/></Installation><Dependencies/><Assets><Asset Type="Microsoft.VisualStudio.Code.Manifest" Path="extension/package.json" Addressable="true"/></Assets></PackageManifest>`) },
        { name: "extension/package.json", data: fs.readFileSync(path.join(AUTO_DIR, "package.json")) },
        { name: "extension/extension.js", data: fs.readFileSync(path.join(AUTO_DIR, "extension.js")) },
    ]);
}

function installAutopatch() {
    const pkg = JSON.parse(fs.readFileSync(path.join(AUTO_DIR, "package.json"), "utf8"));
    const id = `${pkg.publisher}.${pkg.name}`.toLowerCase();
    let installed = [];
    try { installed = JSON.parse(fs.readFileSync(path.join(extRoot, "extensions.json"), "utf8")); } catch {}
    if (installed.some((x) => x.identifier.id.toLowerCase() === id && x.version === pkg.version)) {
        console.log(`[ok] ${id} ${pkg.version} 已安裝`);
        return;
    }
    const vsix = path.join(os.tmpdir(), `${id}-${pkg.version}.vsix`);
    fs.writeFileSync(vsix, buildVsix(pkg));
    const r = require("child_process").spawnSync(`code --install-extension "${vsix}" --force`, { shell: true, encoding: "utf8" });
    fs.rmSync(vsix, { force: true });
    if (r.status === 0) console.log(`[done] 已安裝 ${id} ${pkg.version}，之後 CPH 更新會自動重新 patch`);
    else {
        console.error(`[fail] 安裝 ${id} 失敗：${(r.stderr || r.stdout || "").trim()}`);
        process.exitCode = 1;
    }
}

if (require.main === module) {
    const r = patch();
    for (const f of r.changed) console.log(`[done] ${path.basename(path.dirname(path.dirname(f)))} 已 patch`);
    for (const m of r.failed) console.error(`[fail] ${m}`);
    if (!r.changed.length && !r.failed.length) console.log("[ok] CPH 已是最新 patch");
    if (r.failed.length) process.exitCode = 1;
    installAutopatch();
}
