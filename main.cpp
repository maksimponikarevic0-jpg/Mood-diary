#include <iostream>
#include <vector>
#include <fstream>
#include <sstream>
#include <limits>

using namespace std;

struct MoodEntry
{
    string date;
    int mood;
    string comment;
};

vector<MoodEntry> diary;

void loadData()
{
    ifstream file("data.txt");

    if (!file)
        return;

    string line;

    while (getline(file, line))
    {
        stringstream ss(line);

        MoodEntry entry;

        getline(ss, entry.date, '|');

        string moodStr;
        getline(ss, moodStr, '|');
        entry.mood = stoi(moodStr);

        getline(ss, entry.comment);

        diary.push_back(entry);
    }

    file.close();
}

void saveData()
{
    ofstream file("data.txt");

    for (auto &entry : diary)
    {
        file << entry.date << "|"
             << entry.mood << "|"
             << entry.comment << endl;
    }

    file.close();
}

int inputMood()
{
    int mood;

    while (true)
    {
        cout << "Введіть настрій (1-5): ";

        if (!(cin >> mood))
        {
            cout << "Помилка! Введіть число.\n";

            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            continue;
        }

        if (mood >= 1 && mood <= 5)
        {
            cin.ignore();
            return mood;
        }

        cout << "Настрій повинен бути від 1 до 5.\n";
    }
}

void addEntry()
{
    MoodEntry entry;

    cout << "Дата (YYYY-MM-DD): ";
    getline(cin, entry.date);

    entry.mood = inputMood();

    cout << "Коментар: ";
    getline(cin, entry.comment);

    diary.push_back(entry);

    saveData();

    cout << "Запис успішно додано!\n";
}

void showAll()
{
    if (diary.empty())
    {
        cout << "Записів немає.\n";
        return;
    }

    cout << "\n===== УСІ ЗАПИСИ =====\n";

    for (size_t i = 0; i < diary.size(); i++)
    {
        cout << i + 1 << ". "
             << diary[i].date
             << " | Настрій: "
             << diary[i].mood
             << " | "
             << diary[i].comment
             << endl;
    }
}

void showWeek()
{
    if (diary.empty())
    {
        cout << "Записів немає.\n";
        return;
    }

    cout << "\n===== ОСТАННІ 7 ЗАПИСІВ =====\n";

    int start = 0;

    if (diary.size() > 7)
        start = diary.size() - 7;

    for (size_t i = start; i < diary.size(); i++)
    {
        cout << diary[i].date
             << " | "
             << diary[i].mood
             << " | "
             << diary[i].comment
             << endl;
    }
}

void averageMood()
{
    if (diary.empty())
    {
        cout << "Записів немає.\n";
        return;
    }

    double sum = 0;

    for (auto &entry : diary)
        sum += entry.mood;

    cout << "Середній настрій: "
         << sum / diary.size()
         << endl;
}

void worstDay()
{
    if (diary.empty())
    {
        cout << "Записів немає.\n";
        return;
    }

    MoodEntry worst = diary[0];

    for (auto &entry : diary)
    {
        if (entry.mood < worst.mood)
            worst = entry;
    }

    cout << "\n===== НАЙГІРШИЙ ДЕНЬ =====\n";
    cout << "Дата: " << worst.date << endl;
    cout << "Настрій: " << worst.mood << endl;
    cout << "Коментар: " << worst.comment << endl;
}

int main()
{
    loadData();

    int choice;

    do
    {
        cout << "\n========== ЩОДЕННИК НАСТРОЮ ==========\n";
        cout << "1. Додати запис\n";
        cout << "2. Переглянути всі записи\n";
        cout << "3. Переглянути записи за тиждень\n";
        cout << "4. Середній настрій\n";
        cout << "5. Найгірший день\n";
        cout << "0. Вихід\n";
        cout << "Ваш вибір: ";

        if (!(cin >> choice))
        {
            cout << "Некоректне введення!\n";

            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            continue;
        }

        cin.ignore();

        switch (choice)
        {
            case 1:
                addEntry();
                break;

            case 2:
                showAll();
                break;

            case 3:
                showWeek();
                break;

            case 4:
                averageMood();
                break;

            case 5:
                worstDay();
                break;

            case 0:
                saveData();
                cout << "Дані збережено. До побачення!\n";
                break;

            default:
                cout << "Невірний пункт меню.\n";
        }

    } while (choice != 0);

    return 0;
}