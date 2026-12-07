
#include "../include/Billing.h"

Billing::Billing(double amount)
{
    subtotal = amount;
    gst = 0;
    discount = 0;
    finalTotal = 0;
}

void Billing::displayBill() const
{
    cout << "\n------ FOODPOINT BILL ------" << endl;
    cout << "Subtotal: Rs. " << subtotal << endl;
    cout << "GST: Rs. " << gst << endl;
    cout << "Discount: Rs. " << discount << endl;
    cout << "Final Total: Rs. " << finalTotal << endl;
    cout << "----------------------------" << endl;
}

double Billing::getSubtotal() const
{
    return subtotal;
}

double Billing::getGST() const
{
    return gst;
}

double Billing::getDiscount() const
{
    return discount;
}

double Billing::getFinalTotal() const
{
    return finalTotal;
}

Billing::~Billing()
{
}
