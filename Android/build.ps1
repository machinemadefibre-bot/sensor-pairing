param([switch]$AssetsOnly)
$ErrorActionPreference = 'Stop'
Set-Location $PSScriptRoot
New-Item -ItemType Directory -Force '.tools' | Out-Null
if(-not $AssetsOnly) {
    & pwsh -NoProfile -File "$PSScriptRoot\..\工具链\compile.ps1" -InputPath "$PSScriptRoot\uni-x\src" -OutputPath "$PSScriptRoot\uni-x\dist\build\h5" -ViteRoot "$PSScriptRoot\uni-x\src"
    if ($LASTEXITCODE -ne 0) { throw 'uni-app x build failed' }
}
if(-not $env:PAIR_KEYSTORE) { $env:PAIR_KEYSTORE = Join-Path $HOME '.android/thermopair-v1.p12' }
$secretFile = "$env:PAIR_KEYSTORE.dpapi"
if (-not $env:PAIR_PASSWORD) {
    if (Test-Path -LiteralPath $secretFile) {
        $pass = Get-Content -LiteralPath $secretFile | ConvertTo-SecureString
    } elseif (Test-Path -LiteralPath $env:PAIR_KEYSTORE) {
        $pass = Read-Host -AsSecureString 'Keystore password'
    } else {
        New-Item -ItemType Directory -Force (Split-Path $secretFile) | Out-Null
        $buf = New-Object byte[] 32
        [System.Security.Cryptography.RandomNumberGenerator]::Create().GetBytes($buf)
        $pass = ConvertTo-SecureString -String ([Convert]::ToBase64String($buf)) -AsPlainText -Force
        $pass | ConvertFrom-SecureString | Set-Content -LiteralPath $secretFile
    }
    $env:PAIR_PASSWORD = [System.Net.NetworkCredential]::new('', $pass).Password
}
try {
    if($AssetsOnly) { python build.py --assets } else { python build.py }
    if ($LASTEXITCODE -ne 0) { throw 'APK build failed' }
} finally {
    Remove-Item Env:\PAIR_PASSWORD
}

