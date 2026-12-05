#include <string>
#include <iostream>
#include <fstream>
using namespace std;


const int MAX_ROWS = 350; //array size 

    // p2: prototype
int readPrices(string fileName, string dates[], double prices[]);

    // p3: main
int main()
{
    string msftDates[MAX_ROWS];
    double msftPrices[MAX_ROWS];

    int n = readPrices("msft.csv", msftDates, msftPrices);
    cout << "rows read: " << n << endl;

    return 0;
}

    // p4: define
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

        // 1. read the date up to the comma + read the price
    while (count < MAX_ROWS && getline(in, date, ',') && in >> close)
    {
            // 2. skip newline
        in.ignore();

            // 3. store both in arrays at index count++
        dates[count] = date;
        prices[count] = close;
        count++;
    }

    in.close();
    return count;
}
