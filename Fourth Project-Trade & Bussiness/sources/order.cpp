

#include "order.hpp"
using namespace std;

order::order(int _id, string _type, shareholder *_orderer, int _number_of_shares, int _suggested_price, company *_company)
    : orderer(_orderer), the_company(_company)
{
    identifier = _id;
    type = _type;
    number_of_shares = _number_of_shares;
    suggested_price = _suggested_price;
}
int order::get_id() { return identifier; }
string order::get_type() { return type; }
int order::get_price() { return suggested_price; }
int order::get_amount() { return number_of_shares; }
shareholder *order::get_orderer() { return orderer; }
company *order::get_company() { return the_company; }