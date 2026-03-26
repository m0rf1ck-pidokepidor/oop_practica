#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <filesystem>
#include <fstream>

#define CLR_RESET   "\33[0m"
#define CLR_BLACK   "\33[30m"
#define CLR_RED     "\33[31m"
#define CLR_GREEN   "\33[32m"
#define CLR_YELLOW  "\33[33m"
#define CLR_BLUE    "\33[34m"
#define CLR_MAGENTA "\33[35m"
#define CLR_CYAN    "\33[36m"
#define CLR_WHITE   "\33[37m"
#define CLR_BOLD    "\33[1m"

#define BG_BLACK   "\33[40m"
#define BG_RED     "\33[41m"
#define BG_GREEN   "\33[42m"
#define BG_YELLOW  "\33[43m"
#define BG_BLUE    "\33[44m"
#define BG_MAGENTA "\33[45m"
#define BG_CYAN    "\33[46m"
#define BG_WHITE   "\33[47m"

enum class Action
{
    UNDEFINED,
    SHOW_HELP,
    PRINT_WD,
    QUIT,
    MAKE_DIR,
    LIST,
    CHANGE_DIR,
    REMOVE,
    EDIT_FILE,
    MOVE_OBJECT
};

std::vector<std::string> tokenize(const std::string& line)
{
    std::vector<std::string> tokens;
    std::istringstream stream(line);
    std::string word;
    while (stream >> word)
        tokens.push_back(word);
    return tokens;
}

Action getAction(const std::string& str)
{
    if (str == "help")     return Action::SHOW_HELP;
    if (str == "pwd")      return Action::PRINT_WD;
    if (str == "exit")     return Action::QUIT;
    if (str == "create")   return Action::MAKE_DIR;
    if (str == "show")     return Action::LIST;
    if (str == "cd")       return Action::CHANGE_DIR;
    if (str == "delete")   return Action::REMOVE;
    if (str == "write")    return Action::EDIT_FILE;
    if (str == "replace")  return Action::MOVE_OBJECT;
    return Action::UNDEFINED;
}

void showHelp()
{
    std::cout << "Доступные команды:\n";
    std::cout << "help " << CLR_YELLOW << "- показать эту справку\n" << CLR_RESET;
    std::cout << "pwd " << CLR_YELLOW << "- показать текущую директорию\n" << CLR_RESET;
    std::cout << "write [имя_файла] " << CLR_YELLOW << "- создать/изменить текстовый файл\n" << CLR_RESET;
    std::cout << "create [имя_папки] " << CLR_YELLOW << "- создать новую папку\n" << CLR_RESET;
    std::cout << "replace [объект] [путь] " << CLR_YELLOW << "- переместить объект в другую директорию\n" << CLR_RESET;
    std::cout << "delete [объект] " << CLR_YELLOW << "- удалить объект\n" << CLR_RESET;
    std::cout << "show " << CLR_YELLOW << "- показать содержимое текущей папки\n" << CLR_RESET;
    std::cout << "cd [папка] " << CLR_YELLOW << "- перейти в указанную папку\n" << CLR_RESET;
    std::cout << "exit " << CLR_YELLOW << "- выйти из программы\n" << CLR_RESET;
}

void changeDirectory(std::filesystem::path& current, const std::vector<std::string>& args)
{
    if (args.size() < 2)
    {
        std::cout << CLR_RED << "Не указано имя папки\n" << CLR_RESET;
        return;
    }
    if (args[1] == "..")
    {
        current = current.parent_path();
        return;
    }
    std::filesystem::path target = current / args[1];
    if (std::filesystem::is_directory(target))
        current = target;
    else
        std::cout << CLR_RED << "Папка \"" << args[1] << "\" не найдена\n" << CLR_RESET;
}


void listDirectory(const std::filesystem::path& current)
{
    try
    {
        for (const auto& entry : std::filesystem::directory_iterator(current))
        {
            if (entry.is_directory())
                std::cout << CLR_BOLD << CLR_BLUE << "[ПАПКА] " << CLR_RESET;
            else
                std::cout << CLR_BLUE << "[ФАЙЛ]  " << CLR_RESET;
            std::cout << entry.path().filename().string() << std::endl;
        }
    }
    catch (...)
    {
        std::cout << CLR_RED << "Ошибка чтения директории\n" << CLR_RESET;
    }
}

void createFolder(const std::filesystem::path& current, const std::vector<std::string>& args)
{
    if (args.size() < 2)
    {
        std::cout << CLR_RED << "Не указано имя папки\n" << CLR_RESET;
        return;
    }
    std::filesystem::path newFolder = current / args[1];
    if (std::filesystem::exists(newFolder))
    {
        std::cout << CLR_RED << "Папка \"" << args[1] << "\" уже существует\n" << CLR_RESET;
        return;
    }
    try
    {
        if (std::filesystem::create_directory(newFolder))
            std::cout << CLR_GREEN << "Папка \"" << args[1] << "\" успешно создана\n" << CLR_RESET;
        else
            std::cout << CLR_RED << "Не удалось создать папку \"" << args[1] << "\"\n" << CLR_RESET;
    }
    catch (const std::filesystem::filesystem_error& e)
    {
        std::cout << CLR_RED << "Ошибка при создании: " << e.what() << CLR_RESET << std::endl;
    }
}

void removeObject(const std::filesystem::path& current, const std::vector<std::string>& args)
{
    if (args.size() < 2)
    {
        std::cout << CLR_RED << "Не указано имя объекта\n" << CLR_RESET;
        return;
    }
    std::filesystem::path target = current / args[1];
    if (!std::filesystem::exists(target))
    {
        std::cout << CLR_RED << "Объект \"" << args[1] << "\" не найден\n" << CLR_RESET;
        return;
    }
    if (std::filesystem::equivalent(target, current))
    {
        std::cout << CLR_RED << "Нельзя удалить текущую директорию\n" << CLR_RESET;
        return;
    }
    try
    {
        if (!std::filesystem::is_empty(target))
        {
            std::cout << CLR_YELLOW << "Внимание! Папка \"" << args[1] << "\" не пуста\n" << CLR_RESET;
            std::cout << CLR_RED << CLR_BOLD
                << "!!1! При любом вводе, отличном от 'y', удаление не произойдёт!!\n"
                << CLR_RESET << "Вы уверены, что хотите продолжить? (y/n): ";
            std::string confirm;
            std::getline(std::cin, confirm);
            if (confirm != "y")
            {
                std::cout << CLR_GREEN << "Удаление отменено\n" << CLR_RESET;
                return;
            }
        }
        if (std::filesystem::remove(target))
            std::cout << CLR_GREEN << "Объект \"" << args[1] << "\" успешно удалён\n" << CLR_RESET;
        else
            std::cout << CLR_RED << "Не удалось удалить \"" << args[1] << "\"\n" << CLR_RESET;
    }
    catch (const std::filesystem::filesystem_error& e)
    {
        std::cout << CLR_RED << "Ошибка при удалении: " << e.what() << CLR_RESET << std::endl;
    }
}

void editTextFile(const std::filesystem::path& current, const std::vector<std::string>& args)
{
    if (args.size() < 2)
    {
        std::cout << CLR_RED << "Не указано имя файла\n" << CLR_RESET;
        return;
    }
    std::filesystem::path filePath = current / args[1];
    if (filePath.extension().empty())
        filePath += ".txt";

    bool exists = std::filesystem::exists(filePath);
    if (exists)
    {
        std::cout << CLR_YELLOW << "Редактирование существующего файла: " << filePath.filename() << CLR_RESET << std::endl;
        std::cout << CLR_CYAN << "\n--- Текущее содержимое ---\n" << CLR_RESET;
        try
        {
            std::ifstream in(filePath);
            std::string line;
            while (std::getline(in, line))
                std::cout << line << std::endl;
            in.close();
            std::cout << CLR_CYAN << "--- Конец содержимого ---\n\n" << CLR_RESET;
        }
        catch (...)
        {
            std::cout << CLR_RED << "Не удалось прочитать файл\n" << CLR_RESET;
        }
    }

    std::cout << CLR_YELLOW
        << (exists ? "Введите новый текст (перезапишет существующий):\n" : "Введите текст для записи в файл:\n");
    std::cout << ">> " << CLR_RESET;
    std::string content;
    std::getline(std::cin, content);
    if (content.empty())
    {
        std::cout << CLR_RED << "Пустой текст, файл не будет создан/обновлён\n" << CLR_RESET;
        return;
    }
    try
    {
        std::ofstream out(filePath);
        out << content;
        out.close();
        if (exists)
            std::cout << CLR_GREEN << "Файл успешно обновлён\n" << CLR_RESET;
        else
            std::cout << CLR_GREEN << "Файл успешно создан\n" << CLR_RESET;
    }
    catch (const std::exception& e)
    {
        std::cout << CLR_RED << "Ошибка записи: " << e.what() << CLR_RESET << std::endl;
    }
}

void moveObject(std::filesystem::path& current, const std::vector<std::string>& args)
{
    if (args.size() < 3)
    {
        std::cout << CLR_RED << "Использование: replace [объект] [путь]\n" << CLR_RESET;
        std::cout << CLR_YELLOW << "Пример: replace myfile.txt ../другая_папка/\n" << CLR_RESET;
        std::cout << CLR_YELLOW << "Пример: replace myfolder C:\\Users\\name\\Documents\n" << CLR_RESET;
        return;
    }

    std::filesystem::path source = current / args[1];
    std::string destStr = args[2];
    if (!std::filesystem::exists(source))
    {
        std::cout << CLR_RED << "Объект \"" << args[1] << "\" не найден\n" << CLR_RESET;
        return;
    }

    bool isDir = std::filesystem::is_directory(source);
    bool isTxt = (!isDir && source.extension() == ".txt");
    if (!isDir && !isTxt)
    {
        std::cout << CLR_RED << "Можно перемещать только папки или .txt файлы\n" << CLR_RESET;
        return;
    }

    std::filesystem::path destination;
    try
    {
        if (destStr.size() > 1 && (destStr[0] == '/' || destStr[0] == '\\' ||
            (destStr.size() > 2 && destStr[1] == ':')))
        {
            destination = std::filesystem::path(destStr);
        }
        else
        {
            destination = current / destStr;
        }
    }
    catch (...)
    {
        std::cout << CLR_RED << "Некорректный путь назначения\n" << CLR_RESET;
        return;
    }

    if (!std::filesystem::exists(destination) || !std::filesystem::is_directory(destination))
    {
        std::cout << CLR_RED << "Путь назначения не существует или не является папкой\n" << CLR_RESET;
        return;
    }

    std::filesystem::path target = destination / source.filename();
    if (std::filesystem::exists(target))
    {
        std::cout << CLR_YELLOW << "В папке назначения уже есть объект с именем \""
            << source.filename().string() << "\"\n" << CLR_RESET;
        std::cout << CLR_RED << CLR_BOLD
            << "!!1! ЕСЛИ ПРОДОЛЖИТЬ, ОБЪЕКТ БУДЕТ ЗАМЕНЁН!!\n" << CLR_RESET;
        std::cout << "Заменить? (y/n): ";
        std::string confirm;
        std::getline(std::cin, confirm);
        if (confirm != "y")
        {
            std::cout << CLR_GREEN << "Перемещение отменено\n" << CLR_RESET;
            return;
        }
        try
        {
            std::filesystem::remove_all(target);
        }
        catch (const std::filesystem::filesystem_error& e)
        {
            std::cout << CLR_RED << "Не удалось удалить существующий объект: " << e.what() << CLR_RESET << std::endl;
            return;
        }
    }

    if (std::filesystem::equivalent(source, target))
    {
        std::cout << CLR_YELLOW << "Источник и назначение совпадают\n" << CLR_RESET;
        return;
    }

    if (isDir)
    {
        try
        {
            std::filesystem::path rel = std::filesystem::relative(destination, source);
            if (!rel.empty() && rel.native()[0] != '.' && rel.native()[0] != '\\')
            {
                std::cout << CLR_RED << "Нельзя переместить папку внутрь себя или своей подпапки\n" << CLR_RESET;
                return;
            }
        }
        catch (...) {}
    }

    try
    {
        std::cout << CLR_YELLOW << "Перемещение: " << source.string()
            << " -> " << target.string() << CLR_RESET << std::endl;
        std::filesystem::rename(source, target);
        if (isDir && std::filesystem::equivalent(source, current))
            current = target;
        std::cout << CLR_GREEN << "Объект \"" << args[1] << "\" успешно перемещён в " << destStr << "\n" << CLR_RESET;
    }
    catch (const std::filesystem::filesystem_error& e)
    {
        std::cout << CLR_RED << "Ошибка при перемещении: " << e.what() << CLR_RESET << std::endl;
        std::cout << CLR_YELLOW << "Выполнить копирование и удаление источника? (y/n): " << CLR_RESET;
        std::string confirm;
        std::getline(std::cin, confirm);
        if (confirm == "y")
        {
            try
            {
                if (isDir)
                {
                    std::filesystem::copy(source, target, std::filesystem::copy_options::recursive);
                    std::filesystem::remove_all(source);
                }
                else
                {
                    std::filesystem::copy_file(source, target);
                    std::filesystem::remove(source);
                }
                if (isDir && std::filesystem::equivalent(source, current))
                    current = target;
                std::cout << CLR_GREEN << "Объект скопирован, исходник удалён\n" << CLR_RESET;
            }
            catch (const std::filesystem::filesystem_error& e2)
            {
                std::cout << CLR_RED << "Не удалось выполнить операцию: " << e2.what() << CLR_RESET << std::endl;
            }
        }
    }
}


int main()
{
    setlocale(LC_ALL, "");
    std::filesystem::path workDir = std::filesystem::current_path();
    std::string userInput;

    std::cout << BG_GREEN << CLR_YELLOW << "hello     \n" << CLR_RESET;

    std::cout << BG_RED << CLR_BOLD << CLR_RED << "\n\nprint!\n" << CLR_RESET;
    std::cout << "\n\n\n" << CLR_WHITE;

    while (true)
    {
        std::cout << "\n=> ";
        std::getline(std::cin, userInput);
        if (userInput.empty())
            break;

        std::vector<std::string> tokens = tokenize(userInput);
        Action act = getAction(tokens[0]);

        switch (act)
        {
        case Action::PRINT_WD:
            std::cout << workDir.string() << CLR_RESET << std::endl;
            break;

        case Action::QUIT:
            std::cout << CLR_BOLD << "Работа завершена!" << CLR_RESET << std::endl;
            return 0;

        case Action::SHOW_HELP:
            showHelp();
            break;

        case Action::CHANGE_DIR:
            changeDirectory(workDir, tokens);
            break;

        case Action::LIST:
            listDirectory(workDir);
            break;

        case Action::MAKE_DIR:
            createFolder(workDir, tokens);
            break;

        case Action::REMOVE:
            removeObject(workDir, tokens);
            break;

        case Action::EDIT_FILE:
            editTextFile(workDir, tokens);
            break;

        case Action::MOVE_OBJECT:
            moveObject(workDir, tokens);
            break;

        default:
            std::cout << CLR_RED << "Неизвестная команда (наберите help)" << CLR_RESET;
            break;
        }
    }

    return 0;
}