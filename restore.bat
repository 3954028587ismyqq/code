@echo off
git add .
git --no-pager diff --staged --stat
git --no-pager diff --staged --shortstat
git --no-pager diff --staged --name-status
choice /c YN /m "restore"
if errorlevel 2 (
    git reset
) else (
    git reset --hard HEAD
    git clean -fd
)
pause