#include "order.hpp"
#include "company.hpp"
#include "shareholder.hpp"
#include <algorithm>
#include <iostream>
#include "constants.hpp"
using namespace std;

company *shareholder::find_company(string name, const map<company *, int> &shares)
{
    for (const auto &[the_company, count] : shares)
    {
        if (the_company->get_name() == name)
        {
            return the_company;
        }
    }
    return nullptr;
}
vector<string> shareholder::arranged_companies(const map<company *, int> &shares)
{
    vector<string> arrange_company;
    for (const auto &[the_company, count] : shares)
    {
        arrange_company.push_back(the_company->get_name());
    }
    sort(arrange_company.begin(), arrange_company.end());
    return arrange_company;
}
void shareholder::locker(int shares_count, int shares_price, company *the_company, string type)
{
    if (type == SELL_TYPE)
    {
        free_shares[the_company] -= shares_count;
        locked_shares[the_company] += shares_count;
    }
    else if (type == BUY_TYPE)
    {
        free_credit -= shares_price * shares_count;
        locked_credit += shares_price * shares_count;
    }
}
shareholder::shareholder(string _username, int _free_credit)
{
    username = _username;
    free_credit = _free_credit;
    locked_credit = 0;
}
void shareholder::set_free_shares(company *the_company, int shares)
{
    if (shares == 0)
    {
        free_shares.erase(the_company);
        return;
    }
    free_shares[the_company] = shares;
}
void shareholder::set_lock_shares(company *the_company, int shares)
{
    if (shares == 0)
    {
        locked_shares.erase(the_company);
        return;
    }
    locked_shares[the_company] = shares;
}
string shareholder::get_username() { return username; }
void shareholder::set_free_credit(int _credit) { free_credit = _credit; }
void shareholder::set_lock_credit(int _credit) { locked_credit = _credit; }
int shareholder::get_free_credit() { return free_credit; }
int shareholder::get_lock_credit() { return locked_credit; }
int shareholder::get_free_share_of_company(company *the_company) { return free_shares[the_company]; }
int shareholder::get_lock_share_of_company(company *the_company) { return locked_shares[the_company]; }
void shareholder::free_assets(string deal_type, order *the_order)
{
    company *the_company = the_order->get_company();
    if (deal_type == SELL_TYPE)
    {
        int locked_share = the_order->get_amount();
        set_free_shares(the_company, get_free_share_of_company(the_company) + locked_share);
        set_lock_shares(the_company, get_lock_share_of_company(the_company) - locked_share);
    }
    if (deal_type == BUY_TYPE)
    {
        set_free_credit(get_free_credit() + ((the_order->get_price()) * (the_order->get_amount())));
        set_lock_credit(get_lock_credit() - ((the_order->get_price()) * (the_order->get_amount())));
    }
}
int shareholder::calculate_total_free_assets()
{
    int total_free_assets = 0;
    int total_free_shares_price = 0;
    for (const auto &[the_company, the_shares_count] : free_shares)
    {
        total_free_shares_price += (free_shares[the_company] * the_company->get_price());
    }
    total_free_assets = total_free_shares_price + free_credit;
    return total_free_assets;
}
void shareholder::print_shares(string share_type)
{
    map<company *, int> shares;
    share_type=="free"? shares=free_shares :shares=locked_shares;
    if (shares.empty())
    {
        cout << EMPTY_STATUS << endl;
        return;
    }
    vector<string> arranged = arranged_companies(shares);
    int number = 1;
    for (string company_name : arranged)
    {
        int amount = shares.at(find_company(company_name, shares));
        if (amount == 0)
        {
            continue;
        }
        cout << number << ". " << company_name << ": " << amount << endl;
        number++;
    }
}