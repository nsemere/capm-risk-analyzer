#include <string>
#include <iostream>
#include <fstream>
#include <cmath>
#include <iomanip>

using namespace std;

const int MAX_ROWS = 350; //array size 




    // P2: prototypes
int readPrices(string fileName, string dates[], double prices[]);
void computeReturns(double prices[], int n, double returns[]);


    // P3: main
int main()
{
        // need comment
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
    } // need comment
    
        // date
    for (int i = 0; i < n; i++)
    {        
        if (msftDates[i] != spyDates[i])
        {
            cout << i;
            return 1;
        }
    }

    double msftReturns[MAX_ROWS];
    double spyReturns[MAX_ROWS];

    computeReturns(msftPrices, n, msftReturns);
        cout << fixed << setprecision(6) << msftReturns[0] << endl;
    computeReturns(spyPrices, n, spyReturns);
        cout << fixed << setprecision(6) << spyReturns[0] << endl;

    return 0;
}




    // P4: definitions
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
void computeReturns(double prices[], int n, double returns[])
{
    for (int i = 1; i < n; i++)
    {
        returns[i - 1] = prices[i] / prices[i - 1] - 1;
    }
}

