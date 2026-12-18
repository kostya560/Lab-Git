#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
using namespace std;

void checkValidInput(istream& in)
{
    if (in.fail())
    {
        throw "Incorrect input";
    }
}

void checkValidParams(int n)
{
    if (n < 4)
    {
        throw "Input correct data";
    }
}

void checkValidInterval(double a, double b, double h)
{
    if (b <= a || h <= 0)
    {
        throw "Incorrect interval or step";
    }
}

double calculate(int n, double x)
{
    double y = 0;

    if (x < 7)
    {
        for (int i = 2; i <= n - 2; i++)
        {
            y += (x - i) * (x - i);
        }
    }
    else
    {
        y = x + 7;
    }

    return y;
}

string formatLine(double x, double y)
{
    ostringstream s;
    s << "x= " << x << "; y= " << y;
    return s.str();
}

void readFromFile(const char* name, int& n, double& a, double& b, double& h)
{
    ifstream fin(name);
    if (!fin.is_open())
    {
        throw "Cannot open input file";
    }
    fin >> n >> a >> b >> h;
    checkValidInput(fin);
    checkValidParams(n);
}

int main()
{
    int n;
    double a, b, h;

    try
    {
        int mode;
        cout << "Input sour67ce: 1 - keyboard, 2 - file input.txt: ";
        cin >> mode;
        checkValidInput(cin);

        if (mode == 1)
        {
            cout << "Input n>=4, n=";
            cin >> n;
            checkValidInput(cin);
            checkValidParams(n);

            cout << "Input a=";
            cin >> a;
            checkValidInput(cin);

            cout << "Input b=";
            cin >> b;
            checkValidInput(cin);

            cout << "Input h=";
            cin >> h;
            checkValidInput(cin);
        }
        else if (mode == 2)
        {
            readFromFile("input.txt", n, a, b, h);
            cout << "Read from file: n=" << n << ", a=" << a << ", b=" << b << ", h=" << h << endl;
        }
        else
        {
            throw "Incorrect mode";
        }

        checkValidInterval(a, b, h);

        vector<string> lines;
        double minY = 0, maxY = 0;
        bool first = true;

        for (double x = a; x <= b + 1e-9; x += h)
        {
            double y = calculate(n, x);
            lines.push_back(formatLine(x, y));

            if (first || y < minY) minY = y;
            if (first || y > maxY) maxY = y;
            first = false;
        }

        for (size_t i = 0; i < lines.size(); i++)
        {
            cout << lines[i] << endl;
        }

        cout << "Points: " << lines.size() << ", min y= " << minY << ", max y= " << maxY << endl;

        char choice;
        cout << "Write results to file? (y/n): ";
        cin >> choice;
        checkValidInput(cin);

        if (choice == 'y' || choice == 'Y')
        {
            ofstream fout("result.txt");
            fout << "Results: n=" << n << ", a=" << a << ", b=" << b << ", h=" << h << endl;
            for (size_t i = 0; i < lines.size(); i++)
            {
                fout << lines[i] << endl;
            }
            fout << "Points: " << lines.size() << ", min y= " << minY << ", max y= " << maxY << endl;
            cout << "Saved to result.txt" << endl;
        }
    }
    catch (const char* ex)
    {
        cout << ex << endl;
        return -1;
    }
    catch (...)
    {
        cout << "Unknown error" << endl;
        return -2;
    }
    return 0;
}