import tkinter as tk
from tkinter import messagebox
import datetime
import random


class RestaurantBilling:
    def __init__(self, root):
        self.root = root
        self.root.title("Restaurant Bill Generator")
        self.root.geometry("900x650")
        self.root.config(bg="#FFE4C4")

        tk.Label(self.root, text="🍽 APNA PES RESTAURANT BILLING SYSTEM 🍽",
                 font=("Arial", 26, "bold"), bg="#8B4513", fg="white").pack(fill="x")

        self.items = {
            "Pizza": 180,
            "Burger": 120,
            "Fries": 70,
            "Biryani": 200,
            "Dal Rice": 150,
            "Cold Drink": 40,
            "Ice Cream": 60,
            "Noodles": 110,
            "Pasta": 130,
            "Cake Slice": 90
        }

        self.quantities = {item: tk.IntVar() for item in self.items}
        self.gst_percent = 5
        self.bill_no = random.randint(1000, 9999)

        # Customer Details Frame
        customer_frame = tk.Frame(self.root, bg="#FFE4C4")
        customer_frame.place(x=15, y=60)

        tk.Label(customer_frame, text="Customer Name:", font=("Arial", 12), bg="#FFE4C4").grid(row=0, column=0)
        self.customer_name_var = tk.StringVar()
        tk.Entry(customer_frame, textvariable=self.customer_name_var, width=22).grid(row=0, column=1)

        tk.Label(customer_frame, text="Phone:", font=("Arial", 12), bg="#FFE4C4").grid(row=0, column=2, padx=15)
        self.customer_phone_var = tk.StringVar()
        tk.Entry(customer_frame, textvariable=self.customer_phone_var, width=18).grid(row=0, column=3)

        tk.Label(customer_frame, text="Payment:", font=("Arial", 12), bg="#FFE4C4").grid(row=0, column=4)
        self.payment_var = tk.StringVar(value="Cash")
        tk.OptionMenu(customer_frame, self.payment_var, "Cash", "UPI", "Credit Card", "Debit Card").grid(row=0, column=5)

        # Menu Frame
        self.menu_frame = tk.Frame(self.root, bd=5, relief="ridge")
        self.menu_frame.place(x=15, y=110, width=430, height=500)
        tk.Label(self.menu_frame, text="Menu", font=("Arial", 20, "bold")).pack()

        row = 50
        for item, price in self.items.items():
            tk.Label(self.menu_frame, text=f"{item} (₹{price})", font=("Arial", 12)).place(x=20, y=row)
            tk.Entry(self.menu_frame, width=5, textvariable=self.quantities[item]).place(x=330, y=row)
            row += 33

        # Bill Frame
        self.bill_frame = tk.Frame(self.root, bd=5, relief="ridge")
        self.bill_frame.place(x=460, y=110, width=430, height=500)

        tk.Label(self.bill_frame, text="Bill Receipt", font=("Arial", 18, "bold")).pack()
        self.text_area = tk.Text(self.bill_frame, font=("Courier New", 12))
        self.text_area.pack(fill="both", expand=True)

        # Buttons
        tk.Button(self.root, text="Generate Bill", command=self.generate_bill,
                  font=("Arial", 14, "bold"), bg="green", fg="white").place(x=180, y=620)
        tk.Button(self.root, text="Reset", command=self.reset,
                  font=("Arial", 14, "bold"), bg="blue", fg="white").place(x=390, y=620)
        tk.Button(self.root, text="Exit", command=self.exit_app,
                  font=("Arial", 14, "bold"), bg="red", fg="white").place(x=580, y=620)

        self.initialize_bill()

    # ---------------- FUNCTIONS ----------------

    def initialize_bill(self):
        self.text_area.delete(1.0, tk.END)
        self.text_area.insert(tk.END, f"""
        ***** APNA PES RESTAURANT *****
 Address: ELECTRONIC CITY, BENGALURU
 ---------------------------------------------
 Bill No : {self.bill_no}
 Date    : {datetime.datetime.now().strftime("%d-%m-%Y %H:%M")}
 ---------------------------------------------
 Item\t\tQty\tPrice
 ---------------------------------------------
""")

    def generate_bill(self):
        total = 0
        bill_body_lines = []

        for item, price in self.items.items():
            qty = self.quantities[item].get()
            if qty > 0:
                cost = qty * price
                total += cost
                name = item if len(item) >= 6 else item + "\t"
                bill_body_lines.append(f"{name}\t{qty}\t₹{cost}")

        if total == 0:
            messagebox.showerror("Error", "No items selected")
            return

        gst_amount = (total * self.gst_percent) / 100
        grand_total = total + gst_amount

        self.initialize_bill()

        cust_name = self.customer_name_var.get().strip() or "Valued Customer"
        cust_phone = self.customer_phone_var.get().strip() or "N/A"
        payment_mode = self.payment_var.get()

        self.text_area.insert(tk.END, f" Customer: {cust_name}\n Phone: {cust_phone}\n Payment: {payment_mode}\n")
        self.text_area.insert(tk.END, " ---------------------------------------------\n")
        self.text_area.insert(tk.END, "\n".join(bill_body_lines) + "\n")
        self.text_area.insert(tk.END, " ---------------------------------------------\n")
        self.text_area.insert(tk.END, f"Subtotal:\t\t\t₹{total}\n")
        self.text_area.insert(tk.END, f"GST ({self.gst_percent}%):\t\t₹{int(gst_amount)}\n")
        self.text_area.insert(tk.END, f"\n *** GRAND TOTAL = ₹{int(grand_total)} ***\n")
        self.text_area.insert(tk.END, " ---------------------------------------------\n")
        self.text_area.insert(tk.END, "\t THANK YOU! VISIT AGAIN 😊\n")

        filename = f"Bill_{self.bill_no}.txt"
        with open(filename, "w", encoding="utf-8") as f:
            f.write(self.text_area.get(1.0, tk.END))

        messagebox.showinfo("Total Amount", f"Grand Total = ₹{int(grand_total)}\nBill saved as {filename}")

    def reset(self):
        for var in self.quantities.values():
            var.set(0)
        self.bill_no = random.randint(1000, 9999)
        self.initialize_bill()

    def exit_app(self):
        self.root.destroy()


# RUN APP
if __name__ == "__main__":
    root = tk.Tk()
    app = RestaurantBilling(root)
    root.mainloop()

