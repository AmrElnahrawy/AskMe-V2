#include <bits/stdc++.h>
using namespace std;
////////////////////////////////// General Functions //////////////////////////////////

int valid_digit(int start, int end)
{
    int input;
    cout << "Enter number in range (" << start << " - " << end << "): ";
    cin >> input;
    if (cin.fail() || !(start <= input && input <= end))
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "ERROR: Invalid input...Try again" << endl;
        cout << "***********************************" << endl;
        return -1;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return input;
}

int valid_digit(string request)
{
    int input;
    cout << request;
    cin >> input;
    if (cin.fail())
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "ERROR: Invalid input...Try again" << endl;
        cout << "***********************************" << endl;
        return -1;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return input;
}

string valid_word(string request)
{
    string input;
    while (true)
    {
        cout << request;
        getline(cin, input);
        if (input.empty())
        {
            cout << "ERROR: Empty input not allowed...Try again" << endl;
            cout << "***********************************" << endl;
            continue;
        }
        if (input.find(' ') != string::npos)
        {
            cout << "ERROR: No space allowed...Try again" << endl;
            cout << "***********************************" << endl;
            continue;
        }
        return input;
    }
}

string valid_text(string request)
{
    string input;
    while (true)
    {
        cout << request;
        getline(cin, input);
        if (input.empty())
        {
            cout << "ERROR: Empty input not allowed...Try again" << endl;
            cout << "***********************************" << endl;
            continue;
        }
        return input;
    }
}

///////////////////////////////////////////////////////////////////////////////////////

class system_user
{
private:
    int id;
    string name;
    string password;
    int anonymity{0};

public:
    system_user() = default;
    system_user(int id, string name, string password, int anonymity = 0)
        : id(id), name(name), password(password), anonymity(anonymity) {}
    int get_id() const
    {
        return id;
    }
    string get_name() const
    {
        return name;
    }
    string get_password() const
    {
        return password;
    }
    int get_anonymity() const
    {
        return anonymity;
    }
    void set_anonymity(int input)
    {
        anonymity = input;
    }
    void print_user() const
    {
         cout << "ID: " << id << "\tName: " << name << endl;
    }
};

class user_question
{
private:
    int id;
    int parent_id{0};
    int anonymity{0};
    int from;
    int to;
    int deleted{0};
    string question;
    string answer{};

public:
    user_question() = default;
    user_question(int id, int parent_id, int anonymity, int from, int to, int deleted, string question, string answer = "")
        : id(id), parent_id(parent_id), anonymity(anonymity), from(from), to(to), deleted(deleted), question(question), answer(answer) {}
    int get_id() const
    {
        return id;
    }
    int get_parent_id() const
    {
        return parent_id;
    }
    int get_anonymity() const
    {
        return anonymity;
    }
    int get_from() const
    {
        return from;
    }
    int get_to() const
    {
        return to;
    }
    int get_deleted() const
    {
        return deleted;
    }
    string get_question() const
    {
        return question;
    }
    string get_answer() const
    {
        return answer;
    }
    void set_anonymity(int input)
    {
        anonymity = input;
    }
    void set_deleted(int input)
    {
        deleted = input;
    }
    void set_answer(string input)
    {
        answer = input;
    }
};

class main_system
{
private:
    map<int, system_user> users_data;
    int last_user{10};
    map<int, user_question> questions;
    int last_question{100};
    void load_users_data()
    {
        ifstream ud("users_data.txt");
        if (ud.fail())
        {
            cout << "Sorry, can't connect to the server" << endl;
            return;
        }
        string line;
        while (getline(ud, line))
        {
            if (line.empty())
                continue;
            int id, anonymity;
            string name, password;
            istringstream iss(line);
            if (iss >> id >> name >> password >> anonymity)
            {
                users_data[id] = system_user(id, name, password, anonymity);
                if (id >= last_user)
                    last_user++;
            }
        }
        ud.close();
        return;
    }
    void load_users_questions()
    {
        ifstream uq("users_questions.txt");
        if (uq.fail())
        {
            cout << "Sorry, can't connect to the server" << endl;
            return;
        }
        string line;
        while (getline(uq, line))
        {
            if (line.empty())
                continue;
            int id, parent_id, anonymity, from, to, deleted;
            string question, answer;
            istringstream iss(line);
            if (iss >> id >> parent_id >> anonymity >> from >> to >> deleted >> question)
            {
                // Convert underscores back to spaces
                replace(question.begin(), question.end(), '_', ' ');
                if (iss >> answer)
                    replace(answer.begin(), answer.end(), '_', ' ');
                else
                    answer = "";
                questions[id] = user_question(id, parent_id, anonymity, from, to, deleted, question, answer);
                if (id >= last_question)
                    last_question++;
            }
        }
        uq.close();
        return;
    }
    int save_user(int id, string name, string password, int anonymity = 0)
    {
        fstream ud("users_data.txt", ios::app);
        if (ud.fail())
        {
            cout << "Sorry, can't connect to the server" << endl;
            cout << "***********************************" << endl;
            return 0;
        }
        ud << id << " ";
        ud << name << " ";
        ud << password << " ";
        ud << anonymity << endl;
        ud.close();
        return 1;
    }
    int save_question(int id, int parent_id, int anonymity, int from, int to, int deleted, string question, string answer = "")
    {
        fstream uq("users_questions.txt", ios::app);
        if (uq.fail())
        {
            cout << "Sorry, can't connect to the server" << endl;
            cout << "***********************************" << endl;
            return 0;
        }
        string q = question;
        string a = answer;
        replace(q.begin(), q.end(), ' ', '_');
        replace(a.begin(), a.end(), ' ', '_');
        uq << id << " ";
        uq << parent_id << " ";
        uq << anonymity << " ";
        uq << from << " ";
        uq << to << " ";
        uq << deleted << " ";
        uq << q << " ";
        uq << a << " ";
        uq << endl;
        uq.close();
        return 1;
    }
    int first_menu()
    {
        int choice;
        while (true)
        {
            cout << "Menu:" << endl;
            cout << "\t1) Login" << endl;
            cout << "\t2) Sign Up" << endl;
            cout << "\t3) Exit" << endl
                 << endl;
            choice = valid_digit(1, 3);
            if (choice == 1)
                return login();
            else if (choice == 2)
                return signup();
            else if (choice == 3)
                exit(0);
        }
        return 0;
    }
    int login()
    {
        // if more than one user are on this page this will cause a bug
        load_users_data();
        string name, password;
        int crnt_id{0};
        int attempts{3};
        while (attempts)
        {
            name = valid_word("Enter user name: ");
            for (auto &pair : users_data)
            {
                if (name == pair.second.get_name())
                {
                    crnt_id = pair.first;
                    break;
                }
            }
            password = valid_word("Enter password: ");
            if (crnt_id != 0 && password == users_data[crnt_id].get_password())
            {
                cout << "***********************************" << endl;
                return crnt_id;
            }
            crnt_id = 0;
            attempts--;
            if (attempts > 0)
            {
                cout << "Wrong name or password. Try again (" << attempts << " attempts left)" << endl;
            }
            else
            {
                cout << "Too many failed attempts. Access denied." << endl;
            }
            cout << "***********************************" << endl;
        }
        cout << "Login failed. Returning to main menu." << endl;
        cout << "***********************************" << endl;
        return 0;
    }
    int signup()
    {
        // if more than one user are on this page this will cause a bug
        load_users_data();
        string name, password;
        while (true)
        {
            int flag{0};
            name = valid_word("Enter user name: ");
            for (auto &pair : users_data)
            {
                if (name == pair.second.get_name())
                {
                    cout << "This name already exist. Please try another name" << endl;
                    cout << "***********************************" << endl;
                    flag = 1;
                    break;
                }
            }
            if (flag)
                continue;
            password = valid_word("Enter password: ");
            break;
        }
        if (save_user(last_user, name, password))
        {
            users_data.insert({last_user, system_user(last_user, name, password)});

            cout << "***********************************" << endl;
            cout << "Hello " << name << ", your id is [" << last_user << "]" << endl;
            cout << "***********************************" << endl;
            last_user++;
            return last_user - 1;
        }
        return 0;
    }
    int second_menu()
    {
        int choice{-1};
        while (true)
        {
            cout << "Menu:" << endl;
            cout << "\t0) Refresh" << endl;
            cout << "\t1) User Sittings" << endl;
            cout << "\t2) Print Questions To Me" << endl;
            cout << "\t3) Print Questions From Me" << endl;
            cout << "\t4) Answer Question" << endl;
            cout << "\t5) Delete Question" << endl;
            cout << "\t6) Ask Question" << endl;
            cout << "\t7) List System Users" << endl;
            cout << "\t8) Feed" << endl;
            cout << "\t9) Logout" << endl
                 << endl;
            choice = valid_digit(0, 9);
            if (choice != -1)
                break;
        }
        return choice;
    }
    void user_settings(int account)
    {
        int choice;
        if (users_data[account].get_anonymity() == 0)
        {
            while (true)
            {
                cout << "Anonymous questions are allowed" << endl;
                cout << "\t1) Accept public questions only" << endl;
                cout << "\t2) Return" << endl
                     << endl;
                choice = valid_digit(1, 2);
                if (choice == -1)
                    continue;
                if (choice == 1 && save_user(account, users_data[account].get_name(), users_data[account].get_password(), 1))
                    users_data[account].set_anonymity(1);
                if (choice == 2)
                    return;
                break;
            }
        }
        else
        {
            while (true)
            {
                cout << "Anonymous questions are not allowed" << endl;
                cout << "\t1) Accept anonymous questions" << endl;
                cout << "\t2) Return" << endl
                     << endl;
                choice = valid_digit(1, 2);
                if (choice == -1)
                {
                    continue;
                }
                if (choice == 1 && save_user(account, users_data[account].get_name(), users_data[account].get_password(), 0))
                    users_data[account].set_anonymity(0);
                if (choice == 2)
                    return;
                break;
            }
        }
    }
    void questions_to_me(int account)
    {
        int flag = 1;
        cout << "***********************************" << endl;
        for (auto it = questions.begin(); it != questions.end(); ++it)
        {
            if (it->second.get_to() == account && it->second.get_deleted() == 0)
            {
                flag = 0;
                if (it->second.get_parent_id() == 0)
                {
                    cout << "Question ID (" << it->second.get_id() << ")" << (it->second.get_anonymity() == 0 ? " from user " + users_data[it->second.get_from()].get_name() + " ID (" + to_string(it->second.get_from()) + ")" : "") << endl;
                    cout << "\tQuestion: " << it->second.get_question() << endl;
                    cout << (it->second.get_answer().empty() ? "\tNot answered yet\n" : "\tAnswer: " + it->second.get_answer() + "\n") << endl;
                }
                else
                {
                    cout << "Thread: Question ID (" << it->second.get_id() << ")" << (it->second.get_anonymity() == 0 ? " from user " + users_data[it->second.get_from()].get_name() + " ID (" + to_string(it->second.get_from()) + ")" : "") << endl;
                    cout << "\tQuestion: " << it->second.get_question() << endl;
                    cout << (it->second.get_answer().empty() ? "\tNot answered yet\n" : "\tAnswer: " + it->second.get_answer() + "\n") << endl;
                }
            }
        }
        if (flag)
            cout << "No Questions" << endl;
        cout << "***********************************" << endl;
    }
    void questions_from_me(int account)
    {
        int flag = 1;
        cout << "***********************************" << endl;
        for (auto it = questions.begin(); it != questions.end(); ++it)
        {
            if (it->second.get_from() == account && it->second.get_deleted() == 0)
            {
                flag = 0;
                if (it->second.get_parent_id() == 0)
                {
                    cout << "Question ID (" << it->second.get_id() << ")" << (it->second.get_anonymity() == 1 ? " !AQ" : "") << " to user " << users_data[it->second.get_to()].get_name() << " ID (" << it->second.get_to() << ")" << endl;
                    cout << "\tQuestion: " << it->second.get_question() << endl;
                    cout << (it->second.get_answer().empty() ? "\tNot answered yet\n" : "\tAnswer: " + it->second.get_answer() + "\n") << endl;
                }
                else
                {
                    cout << "Thread: Question ID (" << it->second.get_id() << ")" << (it->second.get_anonymity() == 1 ? " !AQ" : "") << " to user " << users_data[it->second.get_to()].get_name() << " ID (" << it->second.get_to() << ")" << endl;
                    cout << "\tQuestion: " << it->second.get_question() << endl;
                    cout << (it->second.get_answer().empty() ? "\tNot answered yet\n" : "\tAnswer: " + it->second.get_answer() + "\n") << endl;
                }
            }
        }
        if (flag)
            cout << "No Questions" << endl;
        cout << "***********************************" << endl;
    }
    void answer_question(int account)
    {
        int input;
        int flag = 1;
        while (true)
        {
            input = valid_digit("Enter Question id or 0 to cancel: ");
            if (input == -1)
                continue;
            if (input == 0)
                return;
            for (auto &pair : questions)
            {
                if (input == pair.first)
                {
                    if (account != pair.second.get_to())
                    {
                        flag = 2;
                        break;
                    }
                    flag = 0;
                    break;
                }
            }
            if (flag == 1)
            {
                cout << "ERROR: Question doesn't exist...Try again" << endl;
                cout << "***********************************" << endl;
                continue;
            }
            else if (flag == 2)
            {
                cout << "ERROR: your are not the questioned one" << endl;
                cout << "***********************************" << endl;
                break;
            }
            if (questions[input].get_deleted() == 1)
            {
                cout << "ERROR: Question is already deleted" << endl;
                cout << "***********************************" << endl;
                break;
            }
            cout << "Question ID (" << questions[input].get_id() << ")" << (questions[input].get_anonymity() == 0 ? " from user " + users_data[questions[input].get_from()].get_name() + " ID (" + to_string(questions[input].get_from()) + ")" : "") << endl;
            cout << "\tQuestion: " << questions[input].get_question() << endl;
            cout << (questions[input].get_answer().empty() ? "\tNot answered yet\n" : "\tAnswer: " + questions[input].get_answer() + "\n") << endl;
            if (!questions[input].get_answer().empty())
            {
                cout << "Warning: Already answered. Answer will be updated" << endl;
            }
            string answer;
            while (true)
            {
                cout << "Enter answer ( _ is not allowed ): ";
                getline(cin, answer);
                if (answer.find('_') != string::npos)
                {
                    cout << "ERROR: Invalid input...Try again" << endl;
                    cout << "***********************************" << endl;
                    continue;
                }
                cout << "***********************************" << endl;
                break;
            }
            if (!questions[input].get_answer().empty())
            {
                answer = "(Edited) " + answer;
            }
            if (save_question(questions[input].get_id(), questions[input].get_parent_id(), questions[input].get_anonymity(), questions[input].get_from(), questions[input].get_to(), questions[input].get_deleted(), questions[input].get_question(), answer))
            {
                questions[input].set_answer(answer);
                break;
            }
            return;
        }
    }
    void delete_question(int account)
    {
        int input;
        int flag = 1;
        while (true)
        {
            input = valid_digit("Enter Question id or 0 to cancel: ");
            if (input == -1)
                continue;
            else if (input == 0)
                return;
            for (auto &pair : questions)
            {
                if (input == pair.first)
                {
                    if (account != pair.second.get_from())
                    {
                        flag = 2;
                        break;
                    }
                    flag = 0;
                    break;
                }
            }
            if (flag == 1)
            {
                cout << "ERROR: Question doesn't exist...Try again" << endl;
                cout << "***********************************" << endl;
                continue;
            }
            else if (flag == 2)
            {
                cout << "ERROR: your are not the owner of the Question " << endl;
                cout << "***********************************" << endl;
                break;
            }
            if (questions[input].get_deleted() == 1)
            {
                cout << "ERROR: Question is already deleted" << endl;
                cout << "***********************************" << endl;
                break;
            }
            cout << "***********************************" << endl;
            if (save_question(questions[input].get_id(), questions[input].get_parent_id(), questions[input].get_anonymity(), questions[input].get_from(), questions[input].get_to(), 1, questions[input].get_question(), questions[input].get_answer()))
            {
                questions[input].set_deleted(1);
                break;
            }
            return;
        }
    }
    void ask_question(int account)
    {
        string question;
        int flag{1}, to, anonymity = 0, parent_id;
        while (true)
        {
            to = valid_digit("Enter user ID or 0 to cancel: ");
            if (to == -1)
                continue;
            else if (to == 0)
            {
                cout << "***********************************" << endl;
                return;
            }
            if (to == account)
            {
                cout << "ERROR: Can't ask yourself" << endl;
                cout << "***********************************" << endl;
                continue;
            }
            for (auto &pair : users_data)
            {
                if (to == pair.first)
                {
                    flag = 0;
                    break;
                }
            }
            if (flag)
            {
                cout << "ERROR: User doesn't exist...Try again" << endl;
                cout << "***********************************" << endl;
                continue;
            }
            break;
        }
        if (users_data[to].get_anonymity() == 1)
        {
            cout << "Note: Anonymous questions are not allowed for this user" << endl;
            anonymity = 0;
        }
        else
        {
            while (true)
            {
                anonymity = valid_digit("Enter 1 for anonymous question else 0: ");
                if (anonymity == -1)
                    continue;
                if (!(anonymity == 0 || anonymity == 1))
                {
                    cout << "ERROR: Invalid input...Try again" << endl;
                    cout << "***********************************" << endl;
                    continue;
                }
                break;
            }
        }
        while (true)
        {
            flag = 1;
            parent_id = valid_digit("For thread question enter Question ID or 0 for new question: ");
            if (parent_id == -1)
                continue;
            else if (parent_id == 0)
                break;
            for (auto &pair : questions)
            {
                if (parent_id == pair.second.get_id() && pair.second.get_deleted() == 0)
                {
                    if (pair.second.get_parent_id() != 0)
                    {
                        flag = 2;
                        break;
                    }
                    flag = 0;
                    break;
                }
            }
            if (flag == 1)
            {
                cout << "ERROR: the main question is deleted or doesn't exist" << endl;
                cout << "***********************************" << endl;
                continue;
            }
            else if (flag == 2)
            {
                cout << "ERROR: Can't ask a question to a thread" << endl;
                cout << "***********************************" << endl;
                continue;
            }
            break;
        }
        while (true)
        {
            cout << "Enter question ( _ is not allowed): ";
            getline(cin, question);
            if (question.find('_') != string::npos)
            {
                cout << "ERROR: Invalid input...Try again" << endl;
                cout << "***********************************" << endl;
                continue;
            }
            cout << "***********************************" << endl;
            break;
        }
        if (save_question(last_question, parent_id, anonymity, account, to, 0, question))
        {
            questions.insert({last_question, user_question(last_question, parent_id, anonymity, account, to, 0, question)});
            last_question++;
        }
        return;
    }
    void list_system_users()
    {
        if (users_data.empty())
        {
            cout << "No users in the database" << endl;
            cout << "***********************************" << endl;
            return;
        }
        cout << "***********************************" << endl;
        for (const auto &pair : users_data)
        {
            pair.second.print_user();
        }
        cout << "***********************************" << endl;
    }
    void feed()
    {
        int flag = 1;
        cout << "***********************************" << endl;
        for (auto it = questions.begin(); it != questions.end(); ++it)
        {
            if (it->second.get_parent_id() == 0 && it->second.get_deleted() == 0)
            {
                flag = 0;
                cout << "Question ID (" << it->second.get_id() << ")"
                     << (it->second.get_anonymity() == 0 ? " from user " + users_data[it->second.get_from()].get_name() + " ID (" + to_string(it->second.get_from()) + ")" : "")
                     << " to user " << users_data[it->second.get_to()].get_name() << " ID (" << it->second.get_to() << ")" << endl;
                cout << "\tQuestion: " << it->second.get_question() << endl;
                cout << (it->second.get_answer().empty() ? "\tNot answered yet\n" : "\tAnswer: " + it->second.get_answer() + "\n") << endl;
                for (auto it2 = it; it2 != questions.end(); ++it2)
                {
                    if (it2->second.get_parent_id() == it->second.get_id() && it2->second.get_deleted() == 0)
                    {
                        cout << "\tThread: Question ID (" << it2->second.get_id() << ")"
                             << (it2->second.get_anonymity() == 0 ? " from user " + users_data[it2->second.get_from()].get_name() + " ID (" + to_string(it2->second.get_from()) + ")" : "")
                             << " to user " << users_data[it2->second.get_to()].get_name() << " ID (" << it2->second.get_to() << ")" << endl;
                        cout << "\t\tQuestion: " << it2->second.get_question() << endl;
                        cout << (it2->second.get_answer().empty() ? "\t\tNot answered yet\n" : "\t\tAnswer: " + it2->second.get_answer() + "\n") << endl;
                    }
                }
            }
        }
        if (flag)
            cout << "No Questions" << endl;
        cout << "***********************************" << endl;
    }
public:
    void run()
    {
        int choice{0};
        int account;
        while (true)
        {
            load_users_data();
            account = first_menu();
            if (account == 0)
                continue;
            while (true)
            {
                load_users_data();
                load_users_questions();
                choice = second_menu();
                if (choice == 0)
                {
                    cout << "***********************************" << endl;
                    continue;
                }
                else if (choice == 1)
                    user_settings(account);
                else if (choice == 2)
                    questions_to_me(account);
                else if (choice == 3)
                    questions_from_me(account);
                else if (choice == 4)
                    answer_question(account);
                else if (choice == 5)
                    delete_question(account);
                else if (choice == 6)
                    ask_question(account);
                else if (choice == 7)
                    list_system_users();
                else if (choice == 8)
                    feed();
                else if (choice == 9)
                {
                    cout << "***********************************" << endl;
                    break;
                }
            }
        }
    }
};

int main()
{
    fstream file1("users_data.txt", ios::app);
    fstream file2("users_questions.txt", ios::app);
    file1.close();
    file2.close();
    main_system AskMe;
    AskMe.run();
    return 0;
}