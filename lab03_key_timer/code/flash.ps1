param([ValidateSet('base','arr','fast')] [string]$Mode='base')
$ErrorActionPreference = "Stop"
Set-Location -LiteralPath $PSScriptRoot

$roots = @('C:\ST', 'D:\st', "$env:ProgramFiles\STMicroelectronics", "${env:ProgramFiles(x86)}\STMicroelectronics") | Where-Object { Test-Path -LiteralPath $_ }
$openocd = $null
foreach ($root in $roots) {
  $openocd = Get-ChildItem -LiteralPath $root -Filter openocd.exe -Recurse -ErrorAction SilentlyContinue | Select-Object -First 1
  if ($openocd) { break }
}
if (-not $openocd) { throw 'OpenOCD not found (looked under C:\ST, D:\st, Program Files\STMicroelectronics)' }

$scripts = $null
foreach ($root in $roots) {
  $cfg = Get-ChildItem -LiteralPath $root -Recurse -Filter 'stm32f4x.cfg' -ErrorAction SilentlyContinue | Where-Object { $_.DirectoryName -match 'target$' } | Select-Object -First 1
  if ($cfg) { $scripts = Split-Path $cfg.DirectoryName -Parent; break }
}
if (-not $scripts) {
  $tools = Split-Path (Split-Path $openocd.FullName -Parent) -Parent
  $scripts = Join-Path $tools 'share/openocd/scripts'
}

$firmware = if ($Mode -eq 'base') { 'Debug/实验三.elf' } else { "Variants/$Mode/实验三.elf" }
& $openocd.FullName -s $scripts -f './实验三.cfg' -c "program {$firmware} verify reset exit"
if ($LASTEXITCODE -ne 0) { throw 'Flash programming failed' }
