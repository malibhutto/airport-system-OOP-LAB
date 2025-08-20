## Airport Management System (C++)

Console-based airport management project for OOP practice. Features include:

- Admin sign-in (reads usernames/passwords from local files)
- Manage flights (add/update/remove/display)
- Passenger management and booking
- Loyalty points and lounge access based on ticket class
- Baggage recording
- Feedback and complaints with simple reporting

### Build

On Windows using g++ (MinGW):

```bash
g++ -std=c++17 -O2 -Wall final.cpp -o airport.exe
```

Run the program:

```bash
./airport.exe
```

### Credentials

This app reads credentials from two plain-text files located next to the executable:

- `username.txt` — one username per line
- `password.txt` — matching password per line

Example (place these in your local dev environment; do not commit secrets):

```text
# username.txt
admin
user1
```

```text
# password.txt
adminpass
user1pass
```

Note: `.gitignore` excludes these files to prevent accidental leaks.

### Notes

- Requires a Windows console for `_getch()` and `system("cls")`/`system("COLOR 5f")`.
- Sample flights and passengers are seeded for demo.
- Ensure month/day/year/time inputs follow prompts; validation guards are in place.
