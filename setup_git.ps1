# Скрипт для настройки Git репозитория и отправки на GitHub
# Запустите этот скрипт в PowerShell: .\setup_git.ps1

Write-Host "=== Настройка Git репозитория ===" -ForegroundColor Green

# Проверка настроек Git
Write-Host "`nПроверка настроек Git..." -ForegroundColor Yellow
$userName = git config user.name
$userEmail = git config user.email

if (-not $userName) {
    Write-Host "Git user.name не настроен!" -ForegroundColor Red
    $userName = Read-Host "Введите ваше имя для Git"
    git config --global user.name $userName
}

if (-not $userEmail) {
    Write-Host "Git user.email не настроен!" -ForegroundColor Red
    $userEmail = Read-Host "Введите ваш email для Git"
    git config --global user.email $userEmail
}

Write-Host "Текущие настройки:" -ForegroundColor Cyan
Write-Host "  Имя: $userName"
Write-Host "  Email: $userEmail"

# Добавление файлов
Write-Host "`nДобавление файлов в репозиторий..." -ForegroundColor Yellow
git add .

# Проверка статуса
Write-Host "`nСтатус репозитория:" -ForegroundColor Yellow
git status

# Создание первого коммита
Write-Host "`nСоздание первого коммита..." -ForegroundColor Yellow
git commit -m "Initial commit: Приложение для расчета себестоимости тортов"

Write-Host "`n=== Следующие шаги ===" -ForegroundColor Green
Write-Host "1. Создайте репозиторий на GitHub:" -ForegroundColor Cyan
Write-Host "   - Откройте https://github.com" -ForegroundColor White
Write-Host "   - Нажмите 'New repository'" -ForegroundColor White
Write-Host "   - Укажите название (например: cake-cost-calculator)" -ForegroundColor White
Write-Host "   - НЕ устанавливайте галочки на README, .gitignore, license" -ForegroundColor White
Write-Host "   - Нажмите 'Create repository'" -ForegroundColor White

Write-Host "`n2. После создания репозитория выполните команды:" -ForegroundColor Cyan
Write-Host "   git remote add origin https://github.com/YOUR_USERNAME/REPO_NAME.git" -ForegroundColor White
Write-Host "   git branch -M main" -ForegroundColor White
Write-Host "   git push -u origin main" -ForegroundColor White

Write-Host "`nГотово! Репозиторий настроен локально." -ForegroundColor Green

