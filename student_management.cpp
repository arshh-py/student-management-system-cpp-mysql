#include <iostream>
#include <mysql.h>

using namespace std;

class Student
{
private:
    int student_id;
    string name;
    string course;
    float marks;

public:
    bool login(MYSQL *conn)
    {
        string username;
        string password;

        cout << "\nEnter username: ";
        cin >> username;

        cout << "Enter Password: ";
        cin >> password;

        string query = "SELECT * FROM users WHERE username = '" + username +
                       "' AND password = '" + password + "';";

        if (mysql_query(conn, query.c_str()) == 0)
        {
            MYSQL_RES *result = mysql_store_result(conn);

            if (result != NULL)
            {
                MYSQL_ROW row = mysql_fetch_row(result);

                if (row != NULL)
                {
                    cout << "\nLogin Successful\n";

                    mysql_free_result(result);

                    return true;
                }
                else
                {

                    cout << "\nInvalid Username or Password\n";

                    mysql_free_result(result);

                    return false;
                }
            }
        }

        cout << "\nLogin Failed: " << mysql_error(conn) << endl;

        return false;
    }
    void addStudent(MYSQL *conn)
    {

        cout << "\nEnter Student ID: ";
        cin >> student_id;

        cin.ignore();

        cout << "Enter Name: ";
        getline(cin, name);

        cout << "Enter Course: ";
        getline(cin, course);

        cout << "Enter Marks: ";
        cin >> marks;

        string query =
            "INSERT INTO students(student_id,name,course,marks) VALUES (" + to_string(student_id) + ", '" + name + "',  '" + course + "', " + to_string(marks) + ")";

        if (mysql_query(conn, query.c_str()) == 0)
        {
            cout << "\n Student Added Successfully\n";
        }
        else
        {
            cout << "\nInsert Failed: " << mysql_error(conn) << endl;
        }
    }

    void viewAllStudents(MYSQL *conn)
    {
        string query = "SELECT * FROM students;";

        if (mysql_query(conn, query.c_str()) == 0)
        {
            MYSQL_RES *result = mysql_store_result(conn);

            if (result != NULL)
            {

                MYSQL_ROW row;

                cout << "\nID\tName\tCourse\tMarks\n";

                while ((row = mysql_fetch_row(result)))
                {

                    cout << row[0] << "\t"
                         << row[1] << "\t"
                         << row[2] << "\t"
                         << row[3] << endl;
                }

                mysql_free_result(result);
            }
        }
        else
        {
            cout << "\nFetch Failed: " << mysql_error(conn) << endl;
        }
    }

    void searchStudent(MYSQL *conn)
    {

        int search_id;

        cout << "\nEnter Student ID to Search :";
        cin >> search_id;

        string query = "SELECT * FROM students WHERE student_id = " + to_string(search_id) + ";";

        if (mysql_query(conn, query.c_str()) == 0)
        {

            MYSQL_RES *result = mysql_store_result(conn);

            if (result != NULL)
            {
                MYSQL_ROW row = mysql_fetch_row(result);

                if (row != NULL)
                {

                    cout << "\n Student Found\n";

                    cout << "ID: " << row[0] << endl;
                    cout << "Name: " << row[1] << endl;
                    cout << "Course: " << row[2] << endl;
                    cout << "Marks: " << row[3] << endl;
                }
                else
                {
                    cout << "\nStudent not found\n";
                }

                mysql_free_result(result);
            }
        }
        else
        {
            cout << "\nSearch Failed: " << mysql_error(conn) << endl;
        }
    }

    void updateMarks(MYSQL *conn)
    {

        int update_id;
        float new_marks;

        cout << "\nEnter Student ID: ";
        cin >> update_id;

        cout << "Enter new Marks: ";
        cin >> new_marks;

        string query = "UPDATE students SET marks = " + to_string(new_marks) + " WHERE student_id = " + to_string(update_id) + ";";

        if (mysql_query(conn, query.c_str()) == 0)
        {

            if (mysql_affected_rows(conn) > 0)
            {
                cout << "\nMarks Updated Successfully\n";
            }
            else
            {
                cout << "\nStudent not Found\n";
            }
        }
        else
        {
            cout << "\nUpdate Failed: " << mysql_error(conn) << endl;
        }
    }

    void deleteStudent(MYSQL *conn)
    {
        int delete_id;

        cout << "\nEnter Student ID to Delete: ";
        cin >> delete_id;

        string query = "DELETE FROM students WHERE student_id = " + to_string(delete_id) + ";";

        if (mysql_query(conn, query.c_str()) == 0)
        {
            if (mysql_affected_rows(conn) > 0)
            {
                cout << "Student Deleted Successfully\n";
            }
            else
            {
                cout << "\nStudent Not Found\n";
            }
        }
        else
        {
            cout << "\nDelete Failed: " << mysql_error(conn) << endl;
        }
    }
};

int main()
{

    MYSQL *conn = mysql_init(nullptr);

    if (conn == nullptr)
    {
        cout << "MySQL Initialization Failed" << endl;
        return 1;
    }

    conn = mysql_real_connect(
        conn,
        "localhost",
        "root",
        "PASSWORD",
        "student_management",
        0,
        nullptr,
        0);

    if (conn == nullptr)
    {
        cout << "Connection Failed: " << mysql_error(conn) << endl;

        return 1;
    }

    cout << "Connected to Student Management Database Successfully" << endl;

    Student s;
    int choice;

    if (!s.login(conn))
    {
        mysql_close(conn);
        return 0;
    }

    do
    {
        cout << "\n==== Student Management System ====\n";
        cout << "1. Add Student\n";
        cout << "2. View All Students\n";
        cout << "3. Search Student\n";
        cout << "4. Update Marks\n";
        cout << "5. Delete Student\n";
        cout << "6. Exit\n";

        cout << "\n Enter your Choice: ";
        cin >> choice;

        switch (choice)
        {

        case 1:
            s.addStudent(conn);
            break;

        case 2:
            s.viewAllStudents(conn);
            break;

        case 3:
            s.searchStudent(conn);
            break;

        case 4:
            s.updateMarks(conn);
            break;

        case 5:
            s.deleteStudent(conn);
            break;

        case 6:
            cout << "\nThank you\n";
            break;

        default:
            cout << "\nInvalid Choice\n";
        }
    } while (choice != 6);

    mysql_close(conn);

    return 0;
}
