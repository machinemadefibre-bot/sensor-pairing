param(
    [string]$InputPath = (Join-Path $PSScriptRoot '..\Android\uni-x\src'),
    [string]$OutputPath = (Join-Path $PSScriptRoot 'dist'),
    [string]$Platform = 'h5',
    [string]$ViteRoot = $InputPath,
    [string]$HBuilderXRoot = (Join-Path $PSScriptRoot 'HBuilderX')
)
$paths = $ExecutionContext.SessionState.Path
$root = $paths.GetUnresolvedProviderPathFromPSPath($HBuilderXRoot)
$plugins = Join-Path $root 'plugins'
$start = New-Object System.Diagnostics.ProcessStartInfo
$start.FileName = (Get-Command node.exe).Source
$start.UseShellExecute = $false
$start.WorkingDirectory = Join-Path $plugins 'uniapp-cli-vite'
$start.Arguments = ".\node_modules\@dcloudio\vite-plugin-uni\bin\uni.js build -p $Platform"
$start.EnvironmentVariables['HX_APP_ROOT'] = $root
$start.EnvironmentVariables['UNI_HBUILDERX_PLUGINS'] = $plugins
$start.EnvironmentVariables['UNI_INPUT_DIR'] = $paths.GetUnresolvedProviderPathFromPSPath($InputPath)
$start.EnvironmentVariables['UNI_OUTPUT_DIR'] = $paths.GetUnresolvedProviderPathFromPSPath($OutputPath)
$start.EnvironmentVariables['VITE_ROOT_DIR'] = $paths.GetUnresolvedProviderPathFromPSPath($ViteRoot)
$start.EnvironmentVariables['UNI_PLATFORM'] = $Platform
$start.EnvironmentVariables['UNI_APP_X'] = 'true'
$child = [System.Diagnostics.Process]::Start($start)
$child.WaitForExit()
exit $child.ExitCode
