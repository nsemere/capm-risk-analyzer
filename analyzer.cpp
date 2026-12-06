    //included packages
#include <string>
#include <iostream>
#include <fstream>
#include <cmath>
using namespace std;

const int MAX_ROWS = 350; //array size 


    // P2: prototype
int readPrices(std::string fileName, string dates[], double prices[]);

    // P3: main
int main()
{
        //
    string msftDates[MAX_ROWS];
    double msftPrices[MAX_ROWS];

    int n = readPrices("msft.csv", msftDates, msftPrices);
    cout << "read [" << n << "] rows" << endl;

    double spyPrices[MAX_ROWS];
    string spyDates[MAX_ROWS];

    int m = readPrices("spy.csv", spyDates, spyPrices);
    cout << "read [" << m << "] rows" << endl;

    if (n != m)
    {
        cout << "error: row counts differ" << endl;
        return 1;
    } // 
    
        //date
    for (int i = 0; i < n; i++)
    {        
        if (msftDates[i] != spyDates[i])
        {
            cout << i;
            return 1;
        }
    }

    return 0;
}

    // P4: define
int readPrices(string fileName, string dates[], double prices[])
{
    ifstream in(fileName);
    if (!in.is_open())
    {
        cout << "could not open " << fileName << endl;
        return 0;
    }

    string header;
    getline(in, header); // skip "date,close"

    int count = 0;
    string date;
    double close;

    while (count < MAX_ROWS && getline(in, date, ',') && in >> close)
    {
        in.ignore();

        dates[count] = date;
        prices[count] = close;
        count++;
    }

    
    in.close();
    return count;
}




