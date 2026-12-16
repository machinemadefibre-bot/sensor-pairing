param([string]$Zig='zig',[switch]$UseBuiltModule,[switch]$Offline)
$ErrorActionPreference='Stop'
& (Join-Path $PSScriptRoot 'native.ps1') -Zig $Zig -UseBuiltModule:$UseBuiltModule
$project=Join-Path $PSScriptRoot 'WinUI/SensorLabels.csproj'
$destination=Join-Path $PSScriptRoot 'build/publish'
$env:DOTNET_CLI_HOME=Join-Path $PSScriptRoot 'build/dotnet'
$env:DOTNET_CLI_TELEMETRY_OPTOUT='1'
$env:DOTNET_NOLOGO='1'
$env:DOTNET_GENERATE_ASPNET_CERTIFICATE='false'
$env:DOTNET_ADD_GLOBAL_TOOLS_TO_PATH='false'
$env:DOTNET_CLI_WORKLOAD_UPDATE_NOTIFY_DISABLE='true'
$flags=@('-r','win-x64','-p:Configuration=Release','-p:Platform=x64','-p:UseSharedCompilation=false')
$source=@()
if($Offline) {
    $local=New-Item -ItemType Directory -Force -Path (Join-Path $env:DOTNET_CLI_HOME 'packages')
    $source=@('--source',$local.FullName,'--packages',$local.FullName,"-p:RestoreFallbackFolders=$env:USERPROFILE\.nuget\packages")
}
dotnet restore $project @flags @source
if ($LASTEXITCODE){throw 'restore'}
dotnet publish $project @flags --no-restore --self-contained true -o $destination
if ($LASTEXITCODE){throw 'publish'}
$bin=Join-Path $PSScriptRoot 'build/制码工具.exe'
Copy-Item -LiteralPath (Join-Path $destination '制码工具.exe') -Destination $bin -Force
Get-FileHash -LiteralPath $bin
