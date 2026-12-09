# CAPM Risk Analyzer (C++)

I built this for my COSC 175 final project. It takes a year of Microsoft and S&P 500 prices and works out how risky Microsoft is compared to the market, and what return an investor should want for holding it. It's the same idea as the discount rate in my Visa/Mastercard model, just written from scratch in C++.

## What it does

1. **Reads the data:** a year of daily closes for MSFT and SPY from two CSV files
2. **Checks the data:** both files open, have enough rows, and line up date by date
3. **Returns:** turns prices into daily % changes
4. **Volatility:** how bumpy each stock's ride is
5. **Beta:** how much MSFT moves when the market moves
6. **CAPM:** the return an investor should want for that risk
7. **Alpha:** whether MSFT beat or missed that return

Then it prints a summary and writes everything to `results.html`.

## How to run it

```
g++ analyzer.cpp -o analyzer
./analyzer
```

Enter the risk-free rate as a decimal (I used `0.0506`, the 10-year Treasury on Dec 1, 2026), then `open results.html`.

## Results

| | MSFT | SPY |
|---|---|---|
| Yearly return | 5.80% | 8.68% |
| Yearly volatility | 34.1% | 15.1% |
| Beta | 0.93 | |
| Cost of equity (CAPM) | 8.41% | |
| Alpha | −2.61% | |

**Why is beta under 1 if MSFT is twice as bumpy?** Most of MSFT's big moves came from its own news, like earnings days in January and July, not from the market. Beta only counts the part that moves with the market, and that's the only part CAPM pays you for.

**Why did MSFT make almost nothing?** Its average daily return works out to 5.8% a year, but $100 turned into about $100.10. Big swings cost you: drop 10% and gain 10% and you're down 1%.

## Course topics

| Topic | Where it shows up |
|---|---|
| File processing | `readPrices()` reads each CSV, `writeResults()` writes `results.html` |
| Arrays and searching | Dates, prices and returns live in parallel arrays, and a loop scans for any mismatched date |
| Functions | Seven functions, each with one job. Arrays get passed by reference |

They feed into each other: files fill the arrays, the functions turn the arrays into results, and the results go back out to a file.

## Tests

| # | Test | Input | Expected | Actual | Result |
|---|---|---|---|---|---|
| 1 | Normal run | 0.0506 | Beta ≈ 0.9265 | 0.926539 | Pass |
| 2 | Bad date | One SPY date changed | Error, stops | "row dates differ … row 4" | Pass |
| 3 | Missing file | spy.csv removed | Error, stops | "could not open spy.csv" | Pass |
| 4 | Rate out of range | 0.35, −0.01, 0.0506 | Rejects two | Asked 3 times | Pass |
| 5 | Rate not a number | abc, 0.0506 | Rejects one | Asked 2 times | Pass |

Screenshots are in `screenshots/`.

## Data

| File | What's in it |
|---|---|
| `msft.csv` | 250 daily closes, Dec 1 2025 to Nov 30 2026, from Nasdaq.com |
| `spy.csv` | Same dates for SPY |
| `results.html` | Sample output at a 0.0506 risk-free rate |

## Limitations

- It only uses one year, and a different year could give a pretty different beta
- SPY stands in for the whole market
- Two big days move beta a lot (0.93 drops to about 0.81 without them)
- The file names are fixed, with a 350-row max

## Website

There's a showcase site in `website/`. Open `website/index.html` in any browser.

![Website](screenshots/website.png)

## What's next

- [ ] **Any stock:** pick the stock file instead of hardcoding `msft.csv`
- [ ] **More history:** handle 5+ years of data
- [ ] **t-test:** check whether the average return is really above zero
- [ ] **Percent output:** show results as percentages instead of decimals

## Acknowledgments

Prices from Nasdaq.com, risk-free rate from FRED (DGS10), and the Zak C++ textbook. I used Claude for the presentation, the website, and for drafting this README. I wrote and tested all the program's logic myself.