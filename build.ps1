# Build script for Advent of Code 2025
# Usage: .\build.ps1 [day_number]
# If day_number is provided, only that day will be built and run
# Otherwise, all days will be built

param(
    [Parameter(Mandatory=$false)]
    [string]$Day
)

# Create build directory if it doesn't exist
if (-not (Test-Path "build")) {
    New-Item -ItemType Directory -Path "build" | Out-Null
}

# Navigate to build directory
Push-Location build

try {
    # Configure CMake
    Write-Host "Configuring CMake..." -ForegroundColor Cyan
    cmake .. -G "Visual Studio 17 2022" 2>&1 | Out-Host
    
    if ($LASTEXITCODE -ne 0) {
        Write-Host "CMake configuration failed. Trying with default generator..." -ForegroundColor Yellow
        cmake .. 2>&1 | Out-Host
    }
    
    if ($LASTEXITCODE -ne 0) {
        Write-Host "CMake configuration failed!" -ForegroundColor Red
        exit 1
    }
    
    # Build
    if ($Day) {
        $target = "day$($Day.PadLeft(2, '0'))"
        Write-Host "Building $target..." -ForegroundColor Cyan
        cmake --build . --config Release --target $target
        
        if ($LASTEXITCODE -eq 0) {
            Write-Host "`nBuild successful! Running $target..." -ForegroundColor Green
            $exePath = "Release\$target.exe"
            if (-not (Test-Path $exePath)) {
                $exePath = "Debug\$target.exe"
            }
            if (-not (Test-Path $exePath)) {
                $exePath = "$target.exe"
            }
            
            if (Test-Path $exePath) {
                Push-Location ..
                & "build\$exePath"
                Pop-Location
            }
        }
    } else {
        Write-Host "Building all targets..." -ForegroundColor Cyan
        cmake --build . --config Release
        
        if ($LASTEXITCODE -eq 0) {
            Write-Host "`nBuild successful!" -ForegroundColor Green
        }
    }
} finally {
    Pop-Location
}
