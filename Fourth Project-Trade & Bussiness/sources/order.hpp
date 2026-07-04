#ifndef _ORDER_HPP
#define _ORDER_HPP

#include <string>

class shareholder;
class company;

class order
{
public:
    order(int _id, std::string _type, shareholder *_orderer, int _number_of_shares, int _suggested_price, company *_company);
    int get_id();
    std::string get_type();
    int get_price();
    int get_amount();
    shareholder *get_orderer();
    company *get_company();

private:
    std::string type;
    shareholder *orderer;
    int number_of_shares;
    int suggested_price;
    company *the_company;
    int identifier;
};

#endif