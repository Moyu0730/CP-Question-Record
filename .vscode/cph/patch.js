// 在 CPH 的 Competitive Companion 處理流程中注入 hook：
//   1. 用 .vscode/cph/route.js 決定存檔路徑（自動建資料夾）
//   2. 新檔自動帶入 route.js 指定的 snippet
// 並讓 .prob 不綁定電腦的使用者路徑（多台電腦共用同一個 repo）：
//   3. .prob 一律存在 workspace 根目錄，忽略 cph.general.saveLocation
//   4. 檔名 hash 改用相對於 workspace 的路徑，srcPath 存相對路徑、讀取時換回當前絕對路徑
// 用法：node .vscode/cph/patch.js   （CPH 更新或 patch.js 修改後重跑一次，然後 Reload Window）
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

// saveLocation 一律回傳 workspace 根目錄（設定值是絕對路徑，換電腦就失效）
const PREF_FROM = 't.getSaveLocationPref=()=>{const e=g("general.saveLocation");';
const PREF_TO = MARK + 't.getSaveLocationPref=()=>{const __w=d.workspace.workspaceFolders;if(__w&&__w.length)return __w[0].uri.fsPath;const e=g("general.saveLocation");';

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

const dirs = fs.readdirSync(extRoot).filter((d) => d.startsWith("divyanshuagrawal.competitive-programming-helper-"));
if (dirs.length === 0) {
    console.error("找不到 CPH extension");
    process.exit(1);
}

for (const d of dirs) {
    const file = path.join(extRoot, d, "dist", "extension.js");
    const orig = file + ".orig";
    // 一律從原始檔重新 patch，patch.js 更新後重跑即可套用新版
    let src = fs.readFileSync(fs.existsSync(orig) ? orig : file, "utf8");
    if (src.includes(MARK)) {
        console.error(`[fail] ${d}：原始檔已含 patch 且沒有 .orig 備份`);
        process.exitCode = 1;
        continue;
    }
    const missing = PATCHES.filter(([a]) => src.split(a).length !== 2);
    if (missing.length) {
        console.error(`[fail] ${d}：找不到注入點（CPH 版本變動，需要更新 patch.js）`);
        process.exitCode = 1;
        continue;
    }
    if (!fs.existsSync(orig)) fs.copyFileSync(file, orig);
    for (const [a, b] of PATCHES) src = src.replace(a, () => b);
    fs.writeFileSync(file, src);
    console.log(`[done] ${d} 已 patch，請執行 Developer: Reload Window`);
}
