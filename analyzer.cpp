// ==================================================================
//                       NS | COSC 175 | F/2026        
//              
//   --------------------- CAPM Risk Analyzer ---------------------
//      Reads 1 year of daily closes for a stock (MSFT) and the
//       market (SPY), then computes returns, volatility, beta,
//      and CAPM cost of equity. Writes results to results.html.
// ==================================================================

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
double stdDev(double values[], int count, double mu);
// P4: risk
double covariance(double x[], double y[], int count, double muX, double muY);
double getRiskFreeRate();
// P5: output
void writeResults(double msftMean, double msftSD, double spyMean, double spySD,
                  double beta, double rf, double costOfEquity, double alpha);


// ------------------ main ------------------
int main()
{
    cout << "------------------------------------------------------------" << endl;
    cout << "--------------------Cost of Equity (CAPM)-------------------" << endl;
    cout << "------------------------------------------------------------" << endl;

    // ---------P1: data---------
    // read msft.csv and spy.csv into parallel arrays
    string msftDates[MAX_ROWS];
    double msftPrices[MAX_ROWS];

    int n = readPrices("msft.csv", msftDates, msftPrices);
    cout << "\nread [" << n << "] rows" << endl;

    double spyPrices[MAX_ROWS];
    string spyDates[MAX_ROWS];

    int m = readPrices("spy.csv", spyDates, spyPrices);
    cout << "read [" << m << "] rows" << endl;
    // need at least 3 prices per file (2 returns) to compute stats
    if (n < 3 || m < 3)
    {
        cout << "error: not enough data to analyze" << endl;
        return 1;
    }
        cout << "error. row counts differ." << endl;    // both files must have the same number of rows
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
    }       cout << "success!\n" << endl;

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
    
    // ---------P4: CAPM---------
    double rf = getRiskFreeRate();
    double marketReturn = spyMean * 252;
    double costOfEquity = rf + beta * (marketReturn - rf);
    double alpha = msftMean * 252 - costOfEquity;   // actual - expected

    // ---------P5: summary---------
    // annualize (252 trading days/year): mean x 252, std dev x sqrt(252)

    cout << fixed << setprecision(6);
    cout << "\nMSFT annual mean: " << msftMean * 252 << endl;
    cout << "MSFT annual volatility (SD):  " << msftSD * sqrt(252) << endl;
    cout << "SPY annual mean: " << spyMean * 252 << endl;
    cout << "SPY annual volatility (SD):  " << spySD * sqrt(252) << endl;
    cout << "\nRisk-Free Rate: " << rf << endl;
    cout << "Cost of Equity: " << costOfEquity << endl;
    cout << "Alpha: " << alpha << endl;
    cout << "Beta (MSFT vs SPY): " << beta << endl;

    // ---------P5: .html website---------
    writeResults(msftMean, msftSD, spyMean, spySD, beta, rf, costOfEquity, alpha);
    cout << "------------------------------------------------------------" << endl;
    cout << "results written to results.html" << endl;
    cout << "run 'open results.html' to open the website on any browser\n" << endl;
    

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
double getRiskFreeRate()
{
    double rf;
    do
    {
        cout << "------------------------------------------------------------" << endl;
        cout << "Enter risk-free rate as a decimal (0 to 0.20): ";
        cin >> rf;
        if (cin.fail())             // user typed something that isn't a number
        {
            cin.clear();            // reset cin so it can read again
            cin.ignore(1000, '\n'); // throw away the bad input
            rf = -1;                // forces the loop to ask again
        }    } while (rf < 0 || rf > 0.20);
    return rf;
}
// writes all results to results.html so they can be opened in a browser
void writeResults(double msftMean, double msftSD, double spyMean, double spySD,
                   double beta, double rf, double costOfEquity, double alpha)
{
    ofstream out("results.html");
    if (!out.is_open())
    {
        cout << "could not write results.html" << endl;
        return;
    }

    out << fixed << setprecision(4);
    out << "<html><head><title>CAPM Risk Analyzer</title></head><body>\n";
    out << "<h1>CAPM Risk Analyzer: MSFT vs SPY</h1>\n";
    out << "<table border='1' cellpadding='6'>\n";
    out << "<tr><th>Measure</th><th>Value</th></tr>\n";
    out << "<tr><td>MSFT annual mean</td><td>" << msftMean * 252 << "</td></tr>\n";
    out << "<tr><td>MSFT annual volatility</td><td>" << msftSD * sqrt(252) << "</td></tr>\n";
    out << "<tr><td>SPY annual mean</td><td>" << spyMean * 252 << "</td></tr>\n";
    out << "<tr><td>SPY annual volatility</td><td>" << spySD * sqrt(252) << "</td></tr>\n";
    out << "<tr><td>Beta</td><td>" << beta << "</td></tr>\n";
    out << "<tr><td>Risk-free rate</td><td>" << rf << "</td></tr>\n";
    out << "<tr><td>Cost of equity (CAPM)</td><td>" << costOfEquity << "</td></tr>\n";
    out << "<tr><td>Alpha</td><td>" << alpha << "</td></tr>\n";
    out << "</table>\n";
    out << "<p>Data: 250 daily closes, Dec 1 2025 to Nov 30 2026.</p>\n";
    // up next...: source? bit more formatting? add a couple sections on prereq knowledge? breaking down 
    //             what the numbers mean for an investor? perhaps even some charts?
    out << "</body></html>\n";

    out.close();
}













