@echo off
git add .
git diff --staged
choice /c YN /m "restore"
if errorlevel 2 (
    git reset
) else (
    git reset --hard HEAD
    git clean -fd
)
pause