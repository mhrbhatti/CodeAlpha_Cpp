#include <iostream>
#include <fstream>
#include <cstring>
using namespace std;

const int MAX_TASKS = 100;

class Task
{
    char title[100];
    bool completed;
public:
    Task()
    {
        strcpy(title, "");
        completed = false;
    }

    void setTask(const char t[])
    {
        strcpy(title, t);
        completed = false;
    }

    void markCompleted()
    {
        completed = true;
    }

    bool isCompleted()
    {
        return completed;
    }

    char* getTitle()
    {
        return title;
    }

    void saveToFile(ofstream& out)
    {
        out << title << "," << completed << endl;
    }

    void loadFromFile(const char line[])
    {
        char temp[120];
        strcpy(temp, line);
        char* token = strtok(temp, ",");
        if (token != NULL) strcpy(title, token);
        token = strtok(NULL, ",");
        if (token != NULL) completed = atoi(token);
    }
};

class ToDoList
{
    Task tasks[MAX_TASKS];
    int taskCount;
public:
    ToDoList()
    {
        taskCount = 0;
    }

    void addTask()
    {
        if (taskCount >= MAX_TASKS)
        {
            cout << "Task list is full!" << endl;
            return;
        }

        cin.ignore();
        char t[100];
        cout << "Enter task: ";
        cin.getline(t, 100);
        tasks[taskCount].setTask(t);
        taskCount++;
        cout << "Task added!" << endl;
    }

    void markTaskCompleted()
    {
        int index;
        cout << "Enter task number to mark completed: ";
        cin >> index;
        if (index > 0 && index <= taskCount)
        {
            tasks[index - 1].markCompleted();
            cout << "Task marked as completed!" << endl;
        }
        else
        {
            cout << "Invalid task number!" << endl;
        }
    }

    void viewTasks(bool showCompleted)
    {
        cout << (showCompleted ? "Completed Tasks:" : "Pending Tasks:") << endl;
        for (int i = 0; i < taskCount; i++)
        {
            if (showCompleted && tasks[i].isCompleted())
            {
                cout << i + 1 << ". " << tasks[i].getTitle() << endl;
            }
            else if (!showCompleted && !tasks[i].isCompleted())
            {
                cout << i + 1 << ". " << tasks[i].getTitle() << endl;
            }
        }
    }

    void saveTasks()
    {
        ofstream out("tasks.txt");
        for (int i = 0; i < taskCount; i++)
        {
            tasks[i].saveToFile(out);
        }
        out.close();
    }

    void loadTasks()
    {
        taskCount = 0;
        ifstream in("tasks.txt");
        char line[120];
        while (in.getline(line, 120) && taskCount < MAX_TASKS)
        {
            tasks[taskCount].loadFromFile(line);
            taskCount++;
        }
        in.close();
    }
};

int main()
{
    ToDoList todo;
    todo.loadTasks();
    int choice;
    do
    {
        cout << "\n--- TO-DO LIST MENU ---\n";
        cout << "1. Add Task\n";
        cout << "2. Mark Task Completed\n";
        cout << "3. View Pending Tasks\n";
        cout << "4. View Completed Tasks\n";
        cout << "5. Save and Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1: todo.addTask(); break;
        case 2: todo.markTaskCompleted(); break;
        case 3: todo.viewTasks(false); break;
        case 4: todo.viewTasks(true); break;
        case 5: todo.saveTasks(); cout << "Tasks saved. Exiting...\n"; break;
        default: cout << "Invalid choice!\n";
        }
    } while (choice != 5);

    return 0;
}
