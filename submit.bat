@echo off
setlocal enabledelayedexpansion
git add .
git --no-pager diff --staged --stat
git --no-pager diff --staged --shortstat
git --no-pager diff --staged --name-status
choice /c YN /m "commit"
if errorlevel 2 (
    git reset
) else (
    set /p str="commit name:"
    git commit -m "!str!"
)
pause