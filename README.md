# Supermarket-Management-System
Description : A C++ Supermarket Managment System built for our CS-101 semester project .
<br/>
Group Members : 3
<br/>
Mohammad Abdal Arif ----> 2026358
<br/>
Bilal Khan ------> 2026167
<br/>
Muhammad Ali ------> 2026417




## How to Run

### Requirements
- A C++ compiler (g++ / MinGW)
- VS Code or any terminal

### Steps
1. **Download the project**
   ```
   git clone https://github.com/mabdalarif/Supermarket-Management-System.git
   ```

2. **Compile the code**
   ```
   g++ main.cpp -o main
   ```

3. **Run the program**
   - Windows: `main.exe`
   - Mac / Linux: `./main`

### Logging in
| User    | How to enter                          |
|---------|---------------------------------------|
| Admin   | Choose `1`, password: `admin123`      |
| Cashier | Choose `2` (no password needed)       |

### Files created by the program
- `products.txt` stores all products (created automatically after the first run)
- `sales.txt` stores the history of all bills

> On the first run, the program starts with 5 sample products (Milk, Bread, Eggs, Rice, Shampoo).



## Test Checklist

### Admin
- [ ] Wrong password is rejected
- [ ] Show products displays the full table
- [ ] Add product works, and a duplicate ID is rejected
- [ ] Update product changes the price
- [ ] Update product adds stock
- [ ] Delete product removes the item
- [ ] Search finds a product by name
- [ ] Low stock report shows items with less than 10 left
- [ ] Sort by price goes from cheapest to most expensive
- [ ] Sales history shows past bills

### Cashier
- [ ] Bill shows the correct subtotal, GST and total
- [ ] 5% discount is applied on Rs 5000 or more
- [ ] Quantity greater than stock is rejected
- [ ] Paying less than the total asks again
- [ ] Stock goes down after a sale

### General
- [ ] Typing letters instead of a number asks again
- [ ] Products are still saved after closing and reopening