#ifndef BILLING_H
#define BILLING_H

#include <iostream>
using namespace std;

class Billing
{
protected:
    double subtotal;
    double gst;
    double discount;
    double finalTotal;

public:
    Billing(double amount);
    virtual void calculateBill() = 0;
    void displayBill() const;

    double getSubtotal() const;
    double getGST() const;
    double getDiscount() const;
    double getFinalTotal() const;

    virtual ~Billing();
};

#endif
