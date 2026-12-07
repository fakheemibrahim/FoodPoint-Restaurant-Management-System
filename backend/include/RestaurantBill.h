
#ifndef RESTAURANTBILL_H
#define RESTAURANTBILL_H

#include "Billing.h"

class RestaurantBill : public Billing
{
public:
    RestaurantBill(double amount);

    void calculateBill() override;
};

#endif
