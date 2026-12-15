# Hospital Patient and Billing Management System (C)

A console-based C project for managing patient registration, doctor assignment, room allocation, and billing with file logging.

## Concepts Used
- **Arrays**: Patient records, doctor list, and room availability tracking
- **Structures**: `Patient`, `Doctor`, and `Billing`
- **Union**: `ContactInfo` (mobile number or emergency landline)
- **Functions**: Modular workflows for registration, doctor assignment, room allocation, and billing
- **Pointers**: Direct record updates using `Patient *` and `Billing *`
- **File Pointers**: Append-only logs saved in `data/patients.txt`, `data/treatments.txt`, and `data/bills.txt`
- **Storage Classes**: `static`, `register`, `auto`, and `extern`

## Build and Run

Using `make`:
```bash
make
./hospital_app
```

Using `gcc` directly (Windows / Linux):
```bash
gcc -Wall -Wextra -std=c11 -Iinclude src/main.c src/hospital.c src/config.c -o hospital_app
./hospital_app
```
