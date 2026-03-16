# 🛒 Ali Express Platform

A console-based e-commerce management system built in C++, simulating an online shopping platform with customer and admin roles, product catalog, shopping cart, and order processing.

---

## 📋 Table of Contents

- [Overview](#overview)
- [Features](#features)
- [Project Structure](#project-structure)
- [Prerequisites](#prerequisites)
- [Getting Started](#getting-started)
- [Usage](#usage)
- [Class Architecture](#class-architecture)
- [Contributing](#contributing)
- [License](#license)

---

## Overview

Ali Express Platform is an object-oriented C++ application that demonstrates core e-commerce concepts through an interactive command-line interface. Users can register as either a **Customer** or an **Admin**, browse a product catalog, manage a shopping cart, and process orders with multiple payment options.

---

## Features

### 👤 User Management
- Register as a **Customer** or **Admin**
- Secure login / logout with username and password validation
- Unique username enforcement

### 🛍️ Customer
- Browse the product catalog
- Add products to a shopping cart
- View cart contents with a running total
- Checkout with order summary
- Choose from multiple payment methods: **Credit Card**, **Debit Card**, or **PayPal**

### 🔧 Admin
- Add new products to the catalog (with duplicate ID prevention)
- View all registered user accounts

### 🏗️ System
- In-memory session management
- Input validation and exception handling
- Dynamic user and product management
- Unique order ID generation per transaction

---

## Project Structure

```
ali_express_platform/
├── ali_express_system.cpp           # Full application source code
└── Ali Express Platform (2024-csre-008).docx  # Project specification document
```

---

## Prerequisites

- A C++ compiler that supports **C++11** or later (e.g., `g++`, `clang++`, MSVC)

---

## Getting Started

### 1. Clone the repository

```bash
git clone https://github.com/muhammad-asif10/ali_express_platform.git
cd ali_express_platform
```

### 2. Compile

**Linux / macOS**
```bash
g++ -std=c++11 ali_express_system.cpp -o ali_express
```

**Windows (MinGW / g++)**
```cmd
g++ -std=c++11 ali_express_system.cpp -o ali_express.exe
```

**Windows (MSVC)**
```cmd
cl /std:c++latest ali_express_system.cpp
```

### 3. Run

**Linux / macOS**
```bash
./ali_express
```

**Windows**
```cmd
ali_express.exe
```

---

## Usage

### Main Menu (before login)

```
====== Ali Express ======
1. Sign Up (Register)
2. Login
0. Exit System
```

### Customer Menu (after login)

```
1. View Products
2. Display My Info
3. Add to Cart
4. View Cart
5. Checkout
9. Logout
0. Exit System
```

### Admin Menu (after login)

```
1. View Products
2. Display My Info
3. Add Product
4. View All Users
9. Logout
0. Exit System
```

### Pre-loaded Product Catalog

| ID | Name        | Price    |
|----|-------------|----------|
| 1  | Smartphone  | $299.99  |
| 2  | Laptop      | $799.49  |
| 3  | Headphones  | $49.99   |
| 4  | T-Shirt     | $19.99   |
| 5  | Handbag     | $120.00  |

### Sample Checkout Output

```
====== Order Summary ======
Order ID    : 1001
Customer    : John Doe
Items       :
  - Smartphone   $299.99
  - Headphones   $49.99
Total       : $349.98
Payment     : Credit Card — Approved
===========================
```

---

## Class Architecture

```
Person  (abstract base)
├── Customer   — cart management, checkout
└── Admin      — product management, user listing

Product        — catalog item (id, name, price)
Payment        — processes payment transactions
Order          — records completed purchases
```

| Class     | Responsibility |
|-----------|----------------|
| `Person`  | Abstract base with shared user properties and authentication |
| `Customer`| Shopping cart operations and order checkout |
| `Admin`   | Product creation and user account viewing |
| `Product` | Stores product data; static product counter |
| `Payment` | Validates and processes selected payment method |
| `Order`   | Captures order details and generates unique order IDs |

---

## Contributing

Contributions are welcome! To contribute:

1. Fork the repository
2. Create a feature branch (`git checkout -b feature/my-feature`)
3. Commit your changes (`git commit -m "Add my feature"`)
4. Push to the branch (`git push origin feature/my-feature`)
5. Open a Pull Request

Please ensure your code compiles cleanly with `-std=c++11` and follows the existing coding style.

---

## License

This project is intended for educational purposes. See the project specification document for academic context.

---

> **Project Code:** 2024-csre-008 &nbsp;|&nbsp; **Author:** Muhammad Asif
