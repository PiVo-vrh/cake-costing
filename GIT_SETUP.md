# Инструкция по созданию Git репозитория и подключению к GitHub

## Шаг 1: Настройка Git (если еще не настроено)

Если вы еще не настроили Git, выполните следующие команды:

```bash
git config --global user.name "Ваше Имя"
git config --global user.email "ваш.email@example.com"
```

## Шаг 2: Инициализация репозитория

Репозиторий уже инициализирован! Теперь нужно добавить файлы.

## Шаг 3: Добавление файлов в репозиторий

```bash
# Добавить все файлы
git add .

# Проверить статус
git status
```

## Шаг 4: Первый коммит

```bash
git commit -m "Initial commit: Приложение для расчета себестоимости тортов"
```

## Шаг 5: Создание репозитория на GitHub

1. Откройте https://github.com и войдите в свой аккаунт
2. Нажмите кнопку **"New"** или **"+"** в правом верхнем углу
3. Выберите **"New repository"**
4. Заполните форму:
   - **Repository name**: `cake-cost-calculator` (или любое другое название)
   - **Description**: "Qt приложение для расчета себестоимости тортов"
   - **Visibility**: выберите Public или Private
   - **НЕ** устанавливайте галочки на "Initialize with README", "Add .gitignore", "Choose a license"
5. Нажмите **"Create repository"**

## Шаг 6: Подключение локального репозитория к GitHub

После создания репозитория на GitHub, выполните команды (замените YOUR_USERNAME на ваш GitHub username):

```bash
# Добавить удаленный репозиторий
git remote add origin https://github.com/YOUR_USERNAME/cake-cost-calculator.git

# Переименовать ветку в main (если нужно)
git branch -M main

# Отправить код на GitHub
git push -u origin main
```

Если используете SSH (рекомендуется для безопасности):

```bash
git remote add origin git@github.com:YOUR_USERNAME/cake-cost-calculator.git
git branch -M main
git push -u origin main
```

## Шаг 7: Аутентификация

При первом push GitHub может запросить аутентификацию:
- Если используете HTTPS, может потребоваться Personal Access Token (PAT)
- Если используете SSH, убедитесь, что у вас настроен SSH ключ

### Создание Personal Access Token (для HTTPS):

1. GitHub → Settings → Developer settings → Personal access tokens → Tokens (classic)
2. Generate new token (classic)
3. Выберите срок действия и права доступа (нужен `repo`)
4. Скопируйте токен и используйте его как пароль при push

## Полезные команды Git

```bash
# Проверить статус
git status

# Посмотреть историю коммитов
git log

# Добавить изменения
git add .

# Сделать коммит
git commit -m "Описание изменений"

# Отправить изменения на GitHub
git push

# Получить изменения с GitHub
git pull

# Посмотреть удаленные репозитории
git remote -v

# Изменить URL удаленного репозитория (если нужно)
git remote set-url origin https://github.com/YOUR_USERNAME/REPO_NAME.git
```

## Решение проблем

### Если забыли добавить .gitignore перед первым коммитом:

```bash
git rm -r --cached build/
git commit -m "Remove build directory from git"
```

### Если нужно обновить удаленный репозиторий:

```bash
git push origin main --force
```

⚠️ **Внимание**: `--force` используется только если вы уверены, что хотите перезаписать историю на GitHub!

## Структура проекта в Git

Следующие файлы/папки НЕ будут добавлены в репозиторий (благодаря .gitignore):
- `build/` - скомпилированные файлы
- `*.exe` - исполняемые файлы
- `CMakeFiles/` - временные файлы CMake
- `*.user` - файлы настроек Qt Creator

Все исходные коды будут в репозитории!

