param([string]$Zig='zig',[switch]$UseBuiltModule)
$ErrorActionPreference='Stop'
Push-Location -LiteralPath $PSScriptRoot
New-Item -ItemType Directory -Force -Path build | Out-Null
if ($UseBuiltModule) {
    Copy-Item -LiteralPath 'module/labels.wasm' -Destination 'build/labels.wasm' -Force
} else {
    $env:ZIG_GLOBAL_CACHE_DIR=Join-Path $env:TEMP 'quick-label-zig-cache'
    $flags=@('cc','-target','wasm32-wasi','-Oz','-DNDEBUG','-mbulk-memory','-Ivendor')
    & $Zig @flags -c src/encoder.c -o build/encoder.o
    if($LASTEXITCODE){throw 'encoder.c'}
    & $Zig @flags -c vendor/qrcodegen.c -o build/qr.o
    if($LASTEXITCODE){throw 'qrcodegen.c'}
    & $Zig wasm-ld --no-entry --strip-all --export=encoding_encode_symbol_bor_byte --export=encoding_get_inputBuffer_bor_byte build/encoder.o build/qr.o -o build/labels.wasm
    if($LASTEXITCODE){throw 'WASM link'}
}
$m3=@('bind','code','compile','core','emit','env','exec','function','info','module','parse') | ForEach-Object { "m3_$_" }
$ccflags=@('-O2','-DNDEBUG','-Ivendor','-Ivendor/wasm3','-Isrc','-std=gnu17','-DUNICODE','-D_UNICODE','-fno-strict-aliasing','-fno-ident')
foreach ($m in $m3){
    & gcc @ccflags -c "vendor/wasm3/$m.c" -o "build/$m.o"
    if ($LASTEXITCODE) { throw "WASM runtime $m" }
}
$objects = $m3 | ForEach-Object { "build/$_.o" }
& ar rcs build/runtime.a @objects
if ($LASTEXITCODE) { throw 'WASM runtime library' }
windres -O coff src/app.rc -o build/res.o
if ($LASTEXITCODE) {throw 'resources'}
gcc @ccflags -Wall -Wextra -Werror -s -shared -static '-Wl,--no-insert-timestamp' src/engine.c src/job.c src/draw.c src/output.c src/png.c src/svg.c src/cli.c src/label.c src/factory.c build/runtime.a build/res.o -lz -lgdi32 -lwinspool -lshell32 -o build/LabelCore.dll
if ($LASTEXITCODE){throw 'LabelCore'}
Get-FileHash build/LabelCore.dll,build/labels.wasm
Pop-Location
