// ============================================================
// CAPM Risk Analyzer
// Natnael Semere | COSC 175 | Fall 2026
// Reads 1 year of daily closes for a stock (MSFT) and the
// market (SPY), then computes returns, volatility, beta,
// and CAPM cost of equity. Writes results to results.html.
// ============================================================

#include <string>
#include <iostream>
#include <fstream>
#include <cmath>
#include <iomanip>

using namespace std;

const int MAX_ROWS = 350; //array size 



// ------------- func prototypes -------------
// P1: input
int readPrices(string fileName, string dates[], double prices[]);
// P2: returns, stats
void computeReturns(double prices[], int n, double returns[]);
double mean(double values[], int count);
double stdDev(double values[], int count, double avg);
// P4: risk
double covariance(double x[], double y[], int count, double muX, double muY);
// up next...: double getRiskFreeRate();          // do-while until 0 <= rf <= 0.20
// P5: output


// ------------------ main ------------------
int main()
{
    // read msft.csv and spy.csv into parrallel arrays
    string msftDates[MAX_ROWS];
    double msftPrices[MAX_ROWS];

    int n = readPrices("msft.csv", msftDates, msftPrices);
    cout << "read [" << n << "] rows" << endl;

    double spyPrices[MAX_ROWS];
    string spyDates[MAX_ROWS];

    int m = readPrices("spy.csv", spyDates, spyPrices);
    cout << "read [" << m << "] rows" << endl;

    // both files must have the same number of rows
    if (n != m)
    {
        cout << "error. row counts differ.\nhint: error can be found on row " << endl;
        return 1;
    }
    
    // row i must be the same day in both files
    for (int i = 0; i < n; i++)
    {        
        if (msftDates[i] != spyDates[i])
        {
            cout << "error. row dates differ.\nhint: error can be found on row " << i << endl;
            return 1;
        }
    }

    // ---------P2: returns---------
    // daily % change: 250 prices -> 249 returns
    double msftReturns[MAX_ROWS];
    double spyReturns[MAX_ROWS];

    computeReturns(msftPrices, n, msftReturns);
    computeReturns(spyPrices, n, spyReturns);

    // ---------P2: stats---------
    int r = n - 1;  // number of returns (day 0 has no return)

    double msftMean = mean(msftReturns, r);
    double msftSD   = stdDev(msftReturns, r, msftMean);
    double spyMean = mean(spyReturns, r);
    double spySD   = stdDev(spyReturns, r, spyMean);

    // ---------P4: beta---------
    double cov = covariance(msftReturns, spyReturns, r, msftMean, spyMean);
    double beta = cov / (spySD * spySD);
    cout << "Beta (MSFT vs SPY): " << beta << endl;
    
    
    
    // ---------P4: CAPM---------
    // up next...: rf             =   getRiskFreeRate()     (do-while, 0 to 0.20)
    // up next...: marketReturn   =   spyMean * 252
    // up next...: costOfEquity   =   rf + beta * (marketReturn - rf)

    // ---------P5: summary---------
    // annualize (252 trading days/year): mean x 252, std dev x sqrt(252)

    cout << fixed << setprecision(6);
    cout << "MSFT annual mean: " << msftMean * 252 << endl;
    cout << "MSFT annual vol:  " << msftSD * sqrt(252) << endl;
    cout << "SPY annual mean: " << spyMean * 252 << endl;
    cout << "SPY annual vol:  " << spySD * sqrt(252) << endl;
    // up next...: beta, rf, cost of equity

    // ---------P5: website---------

    return 0;
}


// ------------- definitions -------------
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
double mean(double values[], int count)
{
    double sum = 0;
    for (int i = 0; i < count; i++)
    {
        sum += values[i];
    }
    return sum / count;
}
double stdDev(double values[], int count, double mu)
{
    double sum = 0;
    for (int i = 0; i < count; i++)
    {
        double diff = values[i] - mu;
        sum += diff * diff;
    }
    double variance = sum / (count - 1);
    return sqrt(variance);

}
double covariance(double x[], double y[], int count, double muX, double muY)
{
    double sum = 0;
    for (int i = 0; i < count; i++)
    {
        double diffX = x[i] - muX;
        double diffY = y[i] - muY;
        sum += diffX * diffY;
    }
    return sum / (count - 1);
}



// up next...: getRiskFreeRate  do-while: prompt, read, repeat if outside 0-0.20



