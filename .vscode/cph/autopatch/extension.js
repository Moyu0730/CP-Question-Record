// 和 CPH 一樣在 "*" 啟動：開 VS Code 時立刻跑 workspace 的 .vscode/cph/patch.js。
// patch 邏輯都在 patch.js（跟著 repo 同步），這裡只負責觸發，所以 patch.js 改了不用重裝。
const vscode = require("vscode");
const fs = require("fs");
const path = require("path");

const CPH_ID = "divyanshuagrawal.competitive-programming-helper";
const same = (a, b) => path.resolve(a).toLowerCase() === path.resolve(b).toLowerCase();

function run() {
    const script = (vscode.workspace.workspaceFolders || [])
        .map((f) => path.join(f.uri.fsPath, ".vscode", "cph", "patch.js"))
        .find((p) => fs.existsSync(p));
    if (!script) return;

    delete require.cache[require.resolve(script)];
    const { changed, failed } = require(script).patch();
    if (failed.length) vscode.window.showWarningMessage(`CPH auto patch：${failed.join("；")}`);

    // 這個 window 用的 CPH 剛被改寫：還沒載入就會直接讀到新檔；已經載入（CPH 剛更新後第一次開）就重啟 extension host
    const cph = vscode.extensions.getExtension(CPH_ID);
    if (!cph) return;
    const main = path.join(cph.extensionPath, "dist", "extension.js");
    if (!changed.some((f) => same(f, main))) return;
    const loaded = cph.isActive || Object.keys(require.cache).some((k) => same(k, main));
    if (loaded) vscode.commands.executeCommand("workbench.action.restartExtensionHost");
}

function safeRun() {
    try {
        run();
    } catch (e) {
        vscode.window.showErrorMessage(`CPH auto patch 失敗：${e.message}`);
    }
}

exports.activate = (context) => {
    safeRun();
    // CPH 在使用中更新時，先幫新版本 patch 好，下次載入就是 patch 過的
    context.subscriptions.push(vscode.extensions.onDidChange(safeRun));
};

exports.deactivate = () => {};
