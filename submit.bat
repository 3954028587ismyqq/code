@echo off
chcp 65001 >nul
setlocal enabledelayedexpansion
git add .
git diff --cached --quiet
if %errorlevel%==0 (
    echo 当前没有需要提交的更改。
    pause
    exit /b
)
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