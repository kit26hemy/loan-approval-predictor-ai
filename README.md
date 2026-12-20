# Loan Approval Predictor

A beginner-friendly AI project. Enter applicant details and the app estimates the chance of loan approval.

- **Frontend:** HTML, CSS, JavaScript (`frontend/`)
- **Backend:** C++ using the single-header library [cpp-httplib](https://github.com/yhirose/cpp-httplib) (`backend/`)
- **"AI" model:** a small logistic-regression style scoring formula (credit score, debt-to-income ratio, employment years, loan size vs income).

## How to run (VS Code)

You need a C++ compiler (g++ / MinGW on Windows, g++ on Linux, clang on Mac).

1. Open the `loan-approval-predictor` folder in VS Code.
2. Open the terminal (Ctrl + `) and run:

**Windows (MinGW g++):**
```
cd backend
g++ main.cpp -o server -std=c++17 -lws2_32 -lcrypt32
server
```

**Linux / Mac:**
```
cd backend
g++ main.cpp -o server -std=c++17 -pthread
./server
```

3. Open **http://localhost:8080** in your browser.

## Push to GitHub
```
git init
git add .
git commit -m "Loan approval predictor"
git branch -M main
git remote add origin https://github.com/<your-username>/loan-approval-predictor.git
git push -u origin main
```

## Project structure
```
loan-approval-predictor/
├── frontend/   index.html, style.css, script.js
├── backend/    main.cpp, httplib.h
└── README.md
```

## Possible improvements
- Train the weights on a real dataset (e.g. Kaggle loan data)
- Store past predictions in a file/database
- Add more inputs (age, property value, etc.)
