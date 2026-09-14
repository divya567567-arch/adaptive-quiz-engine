#include <iostream>

using namespace std;

int main()
{
    char answer;
    int score = 0;

    cout << "==========================" << endl;
    cout << "       C++ QUIZ GAME      " << endl;
    cout << "==========================" << endl;

    // Question 1
    cout << "\nQuestion 1:" << endl;
    cout << "Which keyword is used to check a condition in C++?" << endl;
    cout << "A. if" << endl;
    cout << "B. cout" << endl;
    cout << "C. return" << endl;
    cout << "D. include" << endl;

    cout << "Your answer: ";
    cin >> answer;

    if (answer == 'A' || answer == 'a')
    {
        cout << "Correct!" << endl;
        score++;
    }
    else
    {
        cout << "Incorrect. The correct answer is A." << endl;
    }


    // Question 2
    cout << "\nQuestion 2:" << endl;
    cout << "Which object is used to display output in C++?" << endl;
    cout << "A. cin" << endl;
    cout << "B. cout" << endl;
    cout << "C. int" << endl;
    cout << "D. string" << endl;

    cout << "Your answer: ";
    cin >> answer;

    if (answer == 'B' || answer == 'b')
    {
        cout << "Correct!" << endl;
        score++;
    }
    else
    {
        cout << "Incorrect. The correct answer is B." << endl;
    }


    // Question 3
    cout << "\nQuestion 3:" << endl;
    cout << "Which data type stores whole numbers?" << endl;
    cout << "A. string" << endl;
    cout << "B. double" << endl;
    cout << "C. char" << endl;
    cout << "D. int" << endl;

    cout << "Your answer: ";
    cin >> answer;

    if (answer == 'D' || answer == 'd')
    {
        cout << "Correct!" << endl;
        score++;
    }
    else
    {
        cout << "Incorrect. The correct answer is D." << endl;
    }


    // Question 4
    cout << "\nQuestion 4:" << endl;
    cout << "Which loop is useful when you know how many times to repeat?" << endl;
    cout << "A. if" << endl;
    cout << "B. while" << endl;
    cout << "C. for" << endl;
    cout << "D. switch" << endl;

    cout << "Your answer: ";
    cin >> answer;

    if (answer == 'C' || answer == 'c')
    {
        cout << "Correct!" << endl;
        score++;
    }
    else
    {
        cout << "Incorrect. The correct answer is C." << endl;
    }


    // Question 5
    cout << "\nQuestion 5:" << endl;
    cout << "Which symbol ends most C++ statements?" << endl;
    cout << "A. :" << endl;
    cout << "B. ;" << endl;
    cout << "C. ," << endl;
    cout << "D. ." << endl;

    cout << "Your answer: ";
    cin >> answer;

    if (answer == 'B' || answer == 'b')
    {
        cout << "Correct!" << endl;
        score++;
    }
    else
    {
        cout << "Incorrect. The correct answer is B." << endl;
    }


    cout << "\n==========================" << endl;
    cout << "       QUIZ COMPLETE      " << endl;
    cout << "==========================" << endl;

    cout << "Final Score: " << score << "/5" << endl;

    if (score == 5)
    {
        cout << "Perfect score!" << endl;
    }
    else if (score >= 3)
    {
        cout << "Nice job!" << endl;
    }
    else
    {
        cout << "Keep practicing!" << endl;
    }

    return 0;
}