# 传感器配对 · 本地编译 uni-app x

在 Windows PowerShell 中进入本目录，使用下列命令。已验证的环境为 Windows x64、Node.js 24.19.0、HBuilderX 5.39.2026120809 的本地编译插件。

```powershell
.\compile.ps1 -InputPath ..\Android\uni-x\src -ViteRoot ..\Android\uni-x\src -OutputPath .\dist
```

脚本在 Node 子进程中设置 `UNI_APP_X=true`、`UNI_PLATFORM=h5`、工程和输出路径，调用 `uniapp-cli-vite/node_modules/@dcloudio/vite-plugin-uni/bin/uni.js build -p h5`。该命令只在本机生成 Web 资源。当前工程的 `src/index.html` 引用 `/main.uts`，输入目录和 Vite 根目录都设为 `src`。若工程使用上级目录中的 `index.html` 并引用 `/src/main.uts`，可将 `-ViteRoot` 指向该上级目录。

编译完成后，`dist` 中的 `index.html`、`assets` 和 `static` 按原目录结构放在 Android WebView 的本地站点根目录。应用通过 `https://appassets.androidplatform.net/` 提供本地资源，生成文件中的 `/assets/` 和 `/static/` 都从此根目录加载。APK 打包由 Android 工程完成。

## 更换电脑

[下载官方 Windows 发行包](https://download1.dcloud.net.cn/download/HBuilderX.5.39.2026120809.zip)，解压后把 `HBuilderX` 文件夹与本脚本放在同一层，或使用 `-HBuilderXRoot` 指定已有 HBuilderX 根目录。下载和解压可使用以下命令。

```powershell
curl.exe --fail --location --retry 3 --continue-at - --output HBuilderX.zip https://download1.dcloud.net.cn/download/HBuilderX.5.39.2026120809.zip
Get-FileHash -Algorithm MD5 .\HBuilderX.zip
tar.exe -xf .\HBuilderX.zip HBuilderX/plugins/uniapp-cli-vite HBuilderX/plugins/uniapp-uts-v1
```

发行包响应头中列出的 MD5 为 `7658496532dfc5463dedd065afa7e40d`。本目录的两个插件从该 ZIP 按文件区间提取，并逐文件核验 ZIP CRC。插件自身的版本号如下。

| 相对 HBuilderX 根目录的路径 | 发行版本 |
| --- | --- |
| `plugins/uniapp-cli-vite` | 5.39.2026120713.2644 |
| `plugins/uniapp-uts-v1` | 5.39.2026120819.5854 |

插件随包携带 Vite 5.2.8、Vue 3.4.21、UTS 编译器及 Windows 原生依赖。无需进入插件目录执行 npm install。若已安装完整 HBuilderX，可直接运行 `.\compile.ps1 -HBuilderXRoot 'D:\HBuilderX'`。

[官方 Web 编译说明](https://doc.dcloud.net.cn/uni-app-x/web/)介绍了 UTS 编译到 JavaScript 的行为。本脚本直接调用 5.39 发行包内的插件入口，升级后应复核入口和参数。

## UTS 类型声明

此处已放入 DCloud 的 `hbuilderx-plugin-hbuilderx-language-services@1.1.0-2026111917` 中的 `builtin-dts` 类型声明。重建独立工具链时，可按下列命令提取。已有完整插件时可直接使用。类型声明用于解析 `uni`、`UTSJSONObject` 和计时器返回类型。

```powershell
curl.exe --fail --location --retry 3 --continue-at - --output types.tgz https://registry.npmjs.org/hbuilderx-plugin-hbuilderx-language-services/-/hbuilderx-plugin-hbuilderx-language-services-1.1.0-2026111917.tgz
Get-FileHash -Algorithm SHA512 .\types.tgz
tar.exe -xf .\types.tgz package/hbuilderx-language-services.1.1.0-2026111917.zip
$plugin = '.\HBuilderX\plugins\hbuilderx-language-services'
New-Item -ItemType Directory -Force -Path $plugin
tar.exe -xf .\package\hbuilderx-language-services.1.1.0-2026111917.zip -C $plugin builtin-dts
```

本机已验证此 npm 压缩包的 SHA-512 为 `BA7574E4DAFAEFEC696B65918877A454EE7374072F2A69D06B6FE8C33FC0672687AADD0D5B1351478A647947F7DD0D9D97AF10A44F0BC83D148DD82B8D015F97`。
