param(
  [ValidateSet('Shared','Static','Both')][string]$Linkage = 'Shared',
  [ValidateSet('Release','Debug')][string]$Configuration = 'Release',
  [string]$OpenCVDir = '',
  [string]$Generator = '',
  [int]$Jobs = 4
)
$ErrorActionPreference = 'Stop'
$repo = (Resolve-Path (Join-Path $PSScriptRoot '..')).Path
$cmakeCommand = Get-Command cmake -ErrorAction SilentlyContinue
if ($cmakeCommand) { $cmake = $cmakeCommand.Source }
else {
  $vswhere = Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio\Installer\vswhere.exe'
  if (!(Test-Path $vswhere)) { throw 'CMake 3.24+ or Visual Studio C++ Build Tools is required.' }
  $cmake = & $vswhere -latest -products '*' -find 'Common7\IDE\CommonExtensions\Microsoft\CMake\CMake\bin\cmake.exe' | Select-Object -First 1
  if (!$cmake) { throw 'Install the C++ CMake tools component in Visual Studio Installer.' }
}
function Run-CMake([string[]]$Arguments) {
  & $cmake @Arguments
  if ($LASTEXITCODE -ne 0) { throw "CMake failed ($LASTEXITCODE)" }
}
& python (Join-Path $repo 'scripts\bootstrap_dependencies.py')
if ($LASTEXITCODE -ne 0) { throw 'Dependency bootstrap failed (Python 3.9+ required).' }
$variants = if ($Linkage -eq 'Both') { @('Shared','Static') } else { @($Linkage) }
foreach ($variant in $variants) {
  $binary = Join-Path $repo ('out\' + $variant.ToLowerInvariant())
  $shared = if ($variant -eq 'Shared') { 'ON' } else { 'OFF' }
  $configure = @('-S',$repo,'-B',$binary,'-A','x64',"-DBUILD_SHARED_LIBS=$shared")
  if ($Generator) { $configure += @('-G',$Generator) }
  if ($OpenCVDir) { $configure += "-DOpenCV_DIR=$OpenCVDir" }
  Run-CMake -Arguments $configure
  Run-CMake -Arguments @('--build',$binary,'--config',$Configuration,'--parallel',"$Jobs")
  $ctest = Join-Path (Split-Path $cmake) 'ctest.exe'
  & $ctest --test-dir $binary -C $Configuration --output-on-failure
  if ($LASTEXITCODE -ne 0) { throw "$variant tests failed" }
  $demo = Join-Path $binary "$Configuration\tracking_demo.exe"
  & $demo (Join-Path $binary 'sample-tracking.avi') --roi 50 60 100 80 --headless
  if ($LASTEXITCODE -ne 0) { throw "$variant video test failed" }
}
