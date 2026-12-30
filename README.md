# Vehicle Service & Management System

A console-based **Vehicle Service & Management System** written in C featuring role-based authentication (**Admin** and **User**) and persistent file-based data storage.

---

## Features

- **Role-Based Authentication (`users_db.txt`)**
  - Register new accounts with `admin` or `user` roles.
  - Users are encouraged to register using their **Vehicle Number** as their username/ID.
  - Automatic prompt to register if the user database file does not exist yet.
- **Persistent Vehicle Database (`vehicle_db.txt`)**
  - Records are stored in a pipe-delimited (`|`) text file for easy inspection and persistence across sessions.
- **Access Control & CRUD Operations**
  - **Add Vehicle** *(User Only)*: Add owner, vehicle, license, and service details.
  - **View All Vehicles** *(Admin Only)*: Display a summary list of all registered vehicles.
  - **Search Vehicle** *(Everyone)*: Look up full vehicle details by vehicle number.
  - **Edit Vehicle** *(User: Own Only | Admin: All)*: Update any field of a vehicle record.
  - **Delete Vehicle** *(Admin Only)*: Permanently remove a vehicle record.

---

## Role Permissions

| Action | User | Admin |
| :--- | :---: | :---: |
| Add Vehicle | Yes | No |
| View All Vehicles | No | Yes |
| Search Vehicle | Yes | Yes |
| Edit Vehicle | Own Vehicle Only | All Vehicles |
| Delete Vehicle | No | Yes |

---

## Prerequisites

- A C compiler such as **GCC** (Linux/macOS/Windows via MinGW) or **Clang**.

---

## Getting Started

1. **Compile the program:**
   ```bash
   gcc vehicle.c -o vehicle
   ```

2. **Windows:**
     ```cmd
     vehicle.exe
     ```

---

## Usage

1. When launched, choose **2** to register a new account (or **1** to log in if you already have one).
2. Enter a **Username** (for regular users, use your exact Vehicle Number), **Password**, and **Role** (`admin` or `user`).
3. Log in with your credentials to access the menu options available for your role.

---

## Data Storage Format

The program automatically creates and manages two text files in the same directory as the executable:

- **`users_db.txt`**: Stores user credentials and roles (space-separated).
  ```text
  <username> <password> <role>
  ```
- **`vehicle_db.txt`**: Stores vehicle records (pipe-separated).
  ```text
  vehicleNo|ownerName|mobileNo|type|model|fuelType|licenseNo|licIssue|licExpiry|lastService|serviceCentre
  ```

---

## File Structure

```text
.
├── vehicle.c        # Main source code
├── users_db.txt     # Auto-generated user authentication database
├── vehicle_db.txt   # Auto-generated vehicle records database
└── README.md        # Project documentation
```

---

## Notes

- Avoid using the `|` (pipe) character inside vehicle record inputs, as it is used as the field delimiter in `vehicle_db.txt`.
- This project is intended for educational/demonstration purposes; passwords are stored in plain text in `users_db.txt`.

---

## License

This project is open source and available for educational use.
