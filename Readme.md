# Student Management System (C++)

## 📌 Overview
This project is a **console-based Student Management System** built in **C++**. It allows you to **add, search, and display** student information along with admission, academic, fee, and hostel/mess details. All data is persisted in **CSV files** for easy storage and retrieval.

## 🎯 Features
- Add new students and their details (Admission, Academics, Fees, Hostel & Mess).
- Search and display student details by Roll Number.
- Stores records in CSV files for persistence.
- Modular and reusable class-based structure.
- Simple command-line interface (CLI).

## 🛠️ Technologies Used
- **Language:** C++
- **File Handling:** CSV file storage
- **OOP Concepts:** Classes, Encapsulation

## 📂 Project Structure
```
├── main.cpp                # Main program file
├── students.csv            # Stores student personal details
├── admissions.csv          # Stores admission details
├── academics.csv           # Stores academic details
├── fees.csv                # Stores fee records
└── hostel_and_mess.csv     # Stores hostel and mess records
```
## 🗂️ Sample CSV Data
Below are examples of the CSV files used by this system:


### `students.csv`
```
101,John Doe,Male,Robert Doe,9876543210,123 Main Street
102,Jane Smith,Female,Michael Smith,9876543211,456 Oak Avenue
```


### `admissions.csv`
```
101,2001100,General,2021
102,2001101,OBC,2021
```


### `academics.csv`
```
101,B.Tech,CSE,2021,1,85,B
102,B.Tech,ECE,2021,1,92,A
```


### `fees.csv`
```
101,50000,45000
102,50000,50000
```


### `hostel_and_mess.csv`
```
101,101,1,Vegetarian
102,102,2,Non-Vegetarian
```

## 🚀 How to Run
1. Clone this repository:
```bash
git clone https://github.com/nakshatra-dagwar/student-management-system.git
cd student-management-system
```
2. Compile the program:
```bash
g++ main.cpp -o student_mgmt
```
3. Run the executable:
```bash
./student_mgmt
```

## 📖 Usage
- **Option 1:** Add student and related details.
- **Option 2:** Search and display student information.
- **Option 3:** Exit the program.

## 📝 Notes
- Make sure CSV files are in the same directory as the executable.
- Data is appended to CSV files, so it persists between runs.
- This project focuses on **readability and modularity** for easy scaling.

## 🌟 Future Enhancements
- Add a GUI interface for better usability.
- Implement data validation and error handling.
- Add support for deleting and updating records.
- Store data in a database instead of CSV files.

## 👨‍💻 Author
**Nakshatra Dagwar**  
B.Tech CSE Student | IIIT Tiruchirappalli

---

✨ *If you like this project, give it a ⭐ on GitHub!*
