# The Sealed Diary: Detecting Tampering with Chained Checksums

CS 110: Fundamentals of Computer Programming, Assignment 2

This C++ program is a diary that can find out if someone changes it. Each entry has a **seal** (a number). The program makes the seal from the text. If an entry is edited, its seal no longer matches, and the program shows the error.

## How it works

Each diary entry holds four items:

| Item | Description |
|---|---|
| Date | The date that the user enters |
| Text | The diary text |
| Seal | A number made from the date, the text and the previous seal |
| Previous seal | The seal of the entry before it (0 for entry 1) |

The seal is made from this string:

```
date + text + to_string(previous seal)
```

Because each seal uses the previous seal, the entries make a **chain**. If you edit one entry, every later entry also becomes wrong.

### The seal function

`computeseal()` goes through each character of the text. For each character it does these steps:

1. XOR the seal with the character value plus 165.
2. Multiply the seal by 1000003, add the character value, and take the remainder after division by 100000007 (modulo).

The function has these properties:

- It is **deterministic**: the same text and seed always give the same seal.
- It is **seed-dependent**: a different seed gives a different seal.
- It uses only multiply, add, XOR and modulo.

The seed is the sum of the last 4 digits of every team member ID:

```
SEED = 4503 + 3110 + 7754
```

## Data storage

The diary uses parallel arrays. The maximum is 10 entries.

```cpp
const int MAX = 10;
string dates[MAX];
string texts[MAX];
unsigned int seals[MAX];
unsigned int prevSeals[MAX];
int count = 0;
```

## Functions

| Function | What it does |
|---|---|
| `computeseal()` | Makes a seal from a text and a seed. |
| `addEntry()` | Adds an entry and makes its seal. Rejects the entry if the diary is full. |
| `displayAll()` | Shows the number, date, text, seal and previous seal of every entry. |
| `verifyDiary()` | Checks every entry. Stops at the first bad entry and shows the reason. |
| `tamperEntry()` | Changes the text of an entry that the user chooses. |
| `main()` | Shows the menu and calls the other functions. |

## The menu

| Option | What it does |
|---|---|
| 1. Add | Asks for a date and text. Adds the entry. |
| 2. Display | Shows all entries. |
| 3. Verify | Checks the whole diary. |
| 4. Tamper | Changes the text of one entry. |
| 5. Exit | Stops the program. |

Enter the date **without dashes**, for example `010126`.

The program rejects menu options that are not from 1 to 5. It rejects entry numbers that are not in range.

## The two checks in Verify

For each entry, from the first to the last:

- **Check (a):** The program makes the seal again from the stored date, text and previous seal. The result must be equal to the stored seal.
- **Check (b):** The stored previous seal must be equal to the seal of the entry before it. For entry 1, it must be 0.

If a check fails, the program shows the entry number and which check failed. Then it stops.

## The Tamper option

1. Enter the number of the entry to change.
2. Enter the new text. The program shows "has been tampered with".
3. The program asks if you want to re-seal this entry:
   - **No:** the old seal stays. Verify then fails at this entry (check a).
   - **Yes:** the program makes a new seal for this entry only. The program then asks if you want to update the previous seal of the next entry.

### What happens in each case

| Action | Result in Verify |
|---|---|
| Change the text only | Fails at the changed entry (check a). |
| Change the text and re-seal that entry | The changed entry passes. The next entry fails (check b), because its stored previous seal is the old seal. |
| Change the text, re-seal, and update the next previous seal | The next entry fails (check a), because its seal was made with the old previous seal. |

To hide an edit, you would have to re-seal **every** later entry. This is why one edit breaks all the later entries.

## How to compile and run

You need a C++ compiler that supports C++11, for example g++.

```
g++ -std=c++11 -o diary FILE_NAME.cpp
./diary
```

On Windows, run `diary.exe` in place of `./diary`.

Replace `FILE_NAME.cpp` with the name of the source file.

## Test cases

| # | Test | Expected result |
|---|---|---|
| T1 | Add 4 entries, then Verify | The diary is OK. |
| T2 | Tamper with the text of entry 2, then Verify | Entry 2 fails check (a). |
| T3 | Tamper with entry 2 and re-seal only that entry, then Verify | Entry 3 fails check (b). |
| T4 | Add an 11th entry to a full diary. Enter an invalid menu option or index. | The program rejects each input and shows a message. |

The report (PDF) holds the screenshots and the actual results.

## Team

| Member | Work |
|---|---|
| M. Usman Omer | `computeseal()`, `addEntry()`, `displayAll()` |
| Ahmed Zia | `verifyDiary()`, bug fixes, formatting, report, T1 testing |
| Abdul Hadi | `tamperEntry()`, T2 to T4 testing, GitHub repository |

Replace the letters with the full names of the members.
