# 📱 Telecom Bill Generator (C Programming)

A simple **Console-Based Telecom Billing System** developed in **C Programming**. This project simulates a telecom company's billing system where users can generate telecom bills, view recharge plans, and access developer information through an interactive menu-driven interface.

---

## 📌 Features

- 📄 Generate Telecom Bills
- 📞 Calculate Call Charges
- 💬 Calculate SMS Charges
- 🌐 Calculate Internet Charges
- 🧾 Automatic GST (18%) Calculation
- 📊 Detailed Bill Summary
- 📱 Recharge Plans Menu
- 👨‍💻 Developer Information Section
- 🎨 Console Animations & Loading Effects
- 🟢 Stylish Green Console Interface
- 🔄 Menu Driven Program

---

## 🛠️ Technologies Used

- **Language:** C
- **Compiler:** GCC / MinGW / Turbo C / Code::Blocks
- **Operating System:** Windows
- **Library Used:**
  - `stdio.h`
  - `stdlib.h`
  - `windows.h`

---

## 📂 Project Structure

```
Telecom-Bill-Generator/
│
├── TELECOM_BILL_GENERATOR.c
├── README.md
└── LICENSE (Optional)
```

---

## ⚙️ How It Works

### Step 1

Launch the program.

### Step 2

Choose one of the following options:

```
1. Generate Telecom Bill
2. View Recharge Plans
3. About Developer
4. Exit Program
```

### Step 3

Enter customer details:

- Customer Name
- Mobile Number
- Call Minutes
- SMS Count
- Internet Usage (GB)

### Step 4

The program automatically calculates:

- Call Charges
- SMS Charges
- Internet Charges
- GST (18%)
- Final Bill

### Step 5

View the generated telecom bill.

---

## 💰 Billing Formula

### Call Charges

```
Call Charges = Call Minutes × ₹0.50
```

### SMS Charges

```
SMS Charges = SMS Count × ₹0.20
```

### Internet Charges

```
Internet Charges = Internet Usage × ₹15.00
```

### GST

```
GST = 18% of Subtotal
```

### Final Bill

```
Final Bill = Subtotal + GST
```

---

## 📸 Sample Output

```
################ TELECOM BILL ################

Customer Name : John Doe
Mobile Number : 9876543210

Call Minutes : 150
SMS Used     : 60
Internet     : 20.50 GB

----------------------------------------------

Call Charges      : Rs 75.00
SMS Charges       : Rs 12.00
Internet Charges  : Rs 307.50

GST (18%)         : Rs 70.11

----------------------------------------------

FINAL BILL        : Rs 464.61
```

---

## 📶 Recharge Plans

| Plan | Price | Benefits |
|------|-------|----------|
| Plan 1 | ₹199 | 2GB/Day + Unlimited Calling |
| Plan 2 | ₹399 | 3GB/Day + Unlimited Calling + OTT |
| Plan 3 | ₹699 | 5GB/Day + Gaming + OTT + 5G |
| VIP Plan | ₹999 | Unlimited Internet + Premium Support |

---

## ▶️ How to Compile

Using **GCC**

```bash
gcc TELECOM_BILL_GENERATOR.c -o telecom
```

Run

```bash
telecom.exe
```

---

## 🎯 Future Improvements

- File Handling for Bill History
- Customer Database
- Login System
- Admin Dashboard
- PDF Bill Generation
- Colored UI using ANSI Escape Codes
- Cross-Platform Support
- Monthly Usage Reports

---

## 👨‍💻 Developer

**CYBERBADFIT**

- 💻 C Programmer
- 🌐 Console Application Developer
- 🚀 Passionate about System Programming

---

## ⭐ Support

If you found this project helpful, consider giving it a **⭐ Star** on GitHub.



## 📜 License

This project is licensed under the **MIT License**.

Feel free to use, modify, and distribute this project for learning and educational purposes.



### ❤️ Happy Coding!
**Keep Coding • Keep Learning • Keep Building**
