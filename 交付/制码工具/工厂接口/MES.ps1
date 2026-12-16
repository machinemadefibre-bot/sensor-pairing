$ErrorActionPreference = 'Stop'
$tool = Join-Path $PSScriptRoot '..\制码工具.exe'
& $tool print @args | Out-Null
$code = $LASTEXITCODE

if ($code -in 0,2,3,4,11,12,13,14,15,16,20,21,22 -and $args.Count -ge 3 -and $args[2]) {
    $path = (Get-Item -LiteralPath $args[2]).FullName
    $bytes = [System.IO.File]::ReadAllBytes($path)
    [Console]::OpenStandardOutput().Write($bytes, 0, $bytes.Length)
}
exit $code
