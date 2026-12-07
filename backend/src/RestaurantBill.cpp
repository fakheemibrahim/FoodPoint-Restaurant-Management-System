#include "../include/RestaurantBill.h"

RestaurantBill::RestaurantBill(double amount)
    : Billing(amount)
{
}

void RestaurantBill::calculateBill()
{
    // 10% discount applies when subtotal is Rs. 2000 or more.
    if (subtotal >= 2000)
    {
        discount = subtotal * 0.05;
    }
    else
    {
        discount = 0;
    }

    // GST is calculated on the amount after discount.
    double amountAfterDiscount = subtotal - discount;
    gst = amountAfterDiscount * 0.05;

    finalTotal = amountAfterDiscount + gst;
}
