# Login and Registration System in C++

A console program where users can create an account and log in. Passwords are never saved as plain text. They are stored as salted SHA-256 hashes in a file.

I built this as Task 2 of my C++ Programming Internship at [CodeAlpha](https://www.codealpha.tech).

---

## What it does

The program shows a simple menu with three options: Register, Login and Exit.

- **Register:** you pick a username and password. The program checks both, makes sure the username isn't already taken, and saves your credentials to `users.txt`.
- **Login:** you enter your username and password. The program looks you up in `users.txt`, hashes the password you typed and compares it with the stored hash.
- **Exit:** closes the program.

The real password is never written to the file, only a random salt and the hash made from it.

---

## Features

- Menu-driven interface (Register, Login, Exit)
- Username validation: 3 to 20 characters, only letters, numbers and underscores
- Password validation: at least 6 characters, no spaces
- Duplicate username check when registering
- Passwords stored as a **salted SHA-256 hash**, using a random 16-character salt for each user
- SHA-256 is written in the program itself, so no external library is needed
- Credentials saved in a text file (`users.txt`, created automatically on the first registration)
- Clear messages for every case:
  - registration successful
  - invalid username or password
  - username already exists
  - login successful
  - incorrect password
  - user not found
- Handles non-numeric menu input without crashing

### How a user is stored

Each line in `users.txt` looks like this:

```
username salt hash
```

For example:

```
sneha_13 d2583574ae0bc5da 9f2491484640ffe2bcc1976e39bcf9a0224df86d71815ec8285dd49d3e104ef8
```

When you log in, the program computes `SHA-256(salt + password)` and checks if it matches the saved hash.

---

## Built with

- C++
- g++ (MinGW-w64 on Windows)
- Standard library only: `iostream`, `fstream`, `string`, `sstream`, `random`, `cstdint`, `limits`
- Visual Studio Code (Code::Blocks works too)

---

## How to run it on Windows

### Option 1: g++ from Command Prompt

1. Install a compiler. [MSYS2](https://www.msys2.org/) or MinGW-w64 both work. Make sure `g++` is added to your `PATH`.
2. Open Command Prompt and check it's working:
   ```
   g++ --version
   ```
3. Go to the project folder:
   ```
   cd path\to\CodeAlpha_LoginRegistrationSystem
   ```
4. Compile it:
   ```
   g++ main.cpp -o login.exe
   ```
5. Run it:
   ```
   login.exe
   ```

`users.txt` is created in the folder you run the program from.

### Option 2: Code::Blocks

1. Install Code::Blocks (get the version that comes with MinGW).
2. Open `main.cpp` using **File > Open**.
3. Press **F9** to build and run.

---

## Example run

This is based on a real run of the program. The values after each prompt are what I typed in.

```
===== Login & Registration System =====
1. Register
2. Login
3. Exit
Choice: 1

--- Register ---
Username (3-20 chars, letters/numbers/_): sneha_13
Password (min 6 chars, no spaces): mypass123
Registration successful! You can now log in.

===== Login & Registration System =====
1. Register
2. Login
3. Exit
Choice: 1

--- Register ---
Username (3-20 chars, letters/numbers/_): sneha_13
Error: username already exists.

===== Login & Registration System =====
1. Register
2. Login
3. Exit
Choice: 1

--- Register ---
Username (3-20 chars, letters/numbers/_): ab
Error: invalid username.

===== Login & Registration System =====
1. Register
2. Login
3. Exit
Choice: 2

--- Login ---
Username: sneha_13
Password: wrongpass
Error: incorrect password.

===== Login & Registration System =====
1. Register
2. Login
3. Exit
Choice: 2

--- Login ---
Username: sneha_13
Password: mypass123
Login successful! Welcome, sneha_13.

===== Login & Registration System =====
1. Register
2. Login
3. Exit
Choice: 2

--- Login ---
Username: rahul
Password: abc123
Error: user not found.

===== Login & Registration System =====
1. Register
2. Login
3. Exit
Choice: 3
Goodbye!
```

---

## What I learned

- Splitting a program into functions (`registerUser()`, `loginUser()`, `findUser()` and the validation functions)
- Reading from and writing to files with `ifstream` and `ofstream`
- Parsing a line of text into separate values with `istringstream`
- Why passwords should be hashed and not stored in plain text
- What a salt is and why each user gets their own random one
- How SHA-256 works at a basic level, by implementing it with bitwise operations
- Generating random values with `random_device`
- Validating user input and handling bad menu input with `cin.clear()` and `cin.ignore()`
- Building a menu-driven program with a loop

---

## Limitations

This is a learning project, so some things are kept simple:

- Passwords are visible on screen while typing (no masking)
- There is no limit on login attempts
- There is no way to change or reset a password, or delete an account
- Usernames are case-sensitive, so `Sneha` and `sneha` are different users
- It uses a plain SHA-256 hash with a salt. Real-world systems use slower, purpose-built password hashing algorithms such as bcrypt or Argon2.
- Everything runs in the console, with no GUI

---

## Files

```
CodeAlpha_LoginRegistrationSystem/
├── main.cpp
├── README.md
└── users.txt   (created automatically after the first registration)
```

## About me

**Your Name**
C++ Programming Intern at CodeAlpha
GitHub: [your-username](https://github.com/your-username)
