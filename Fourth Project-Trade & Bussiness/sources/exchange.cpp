
#include "exchange.hpp"
#include "shareholder.hpp"
#include "company.hpp"
#include "order.hpp"
#include "constants.hpp"
#include <iostream>
#include <fstream>
#include <sstream>
using namespace std;

exchange::exchange()
{
    last_order_id = 0;
}
exchange::~exchange()
{
    for (company *company : companies)
    {
        delete company;
    }
    for (shareholder *shareholder : shareholders)
    {
        delete shareholder;
    }
    for (auto const &[id, order] : orders)
    {
        delete order;
    }
}
void exchange::match_process(shareholder *the_user, int shares_count, int shares_price, company *the_company, order *match_order, string deal_type)
{
    if (deal_type == SELL_TYPE)
    {
        the_company->match_shares(match_order, the_user, match_order->get_orderer(), shares_count, shares_price, deal_type);
    }
    else if (deal_type == BUY_TYPE)
    {
        the_company->match_shares(match_order, match_order->get_orderer(), the_user, shares_count, shares_price, deal_type);
    }
    cout << "Order " << last_order_id + 1 << " matched with order " << match_order->get_id() << "." << endl;
    orders.erase(match_order->get_id());
    delete match_order;
    last_order_id++;
}
void exchange::add_order_to_queue(shareholder *the_user, int shares_count, int shares_price, company *the_company, string deal_type)
{
    if (deal_type == BUY_TYPE)
    {
        order *new_order = new order(last_order_id + 1, deal_type, the_user, shares_count, shares_price, the_company);
        the_company->add_order_to_shop_queue(new_order);
        the_user->locker(shares_count, shares_price, the_company, deal_type);
        cout << "Order " << last_order_id + 1 << " queued." << endl;
        orders[last_order_id + 1] = new_order;
        last_order_id++;
    }
    else if (deal_type == SELL_TYPE)
    {
        order *new_order = new order(last_order_id + 1, deal_type, the_user, shares_count, shares_price, the_company);
        the_company->add_order_to_sales_queue(new_order);
        the_user->locker(shares_count, shares_price, the_company, deal_type);
        cout << "Order " << last_order_id + 1 << " queued." << endl;
        orders[last_order_id + 1] = new_order;
        last_order_id++;
    }
}
shareholder *exchange::find_shareholder_by_name(string name)
{
    for (auto shareholder : shareholders)
    {
        if (shareholder->get_username() == name)
            return shareholder;
    }
    return nullptr;
}
company *exchange::find_company_by_name(string name)
{
    for (auto company : companies)
    {
        if (company->get_name() == name)
            return company;
    }
    return nullptr;
}
void exchange::report_portfolio(string username)
{
    shareholder *the_user = find_shareholder_by_name(username);
    if (the_user == nullptr)
    {
        cout << username << " not found." << endl;
        return;
    }
    int total_free_assets = the_user->calculate_total_free_assets();
    int free_credit = the_user->get_free_credit();
    int Locked_credit = the_user->get_lock_credit();
    cout << username << " Portfolio" << endl
         << "Total free assets: $" << total_free_assets << endl
         << "Free credit: $" << free_credit << endl
         << "Locked credit: $" << Locked_credit << endl;
    cout << "Free shares:" << endl;
    the_user->print_shares("free");
    cout << "Locked shares:" << endl;
    the_user->print_shares("lock");
}
void exchange::report_company(string company_name)
{
    company *the_company = find_company_by_name(company_name);
    if (the_company == nullptr)
    {
        cout << company_name << " not found." << endl;
        return;
    }
    cout << company_name << " report" << endl;
    cout << "Current price: $" << the_company->get_price() << endl;
    the_company->print_sales_queue();
    the_company->print_buy_queue();
}
void exchange::read_companies(string file_path)
{
    ifstream file(file_path);
    if (!file.is_open())
    {
        cout << "Error : opening companies file on path " << file_path << endl;
    }
    string line;
    getline(file, line);

    while (getline(file, line))
    {
        stringstream ss(line);
        string name, price_str;
        getline(ss, name, ',');
        getline(ss, price_str, ',');

        int price = stoi(price_str);
        company *new_company = new company(name, price);
        companies.push_back(new_company);
    }
}
void exchange::read_shareholders(string file_path)
{
    ifstream file(file_path);
    if (!file.is_open())
    {
        cout << "Error : opening shareholders file on path " << file_path << endl;
    }
    string line;
    getline(file, line);

    while (getline(file, line))
    {
        stringstream ss(line);
        string username, credit_str, stocks_str;
        getline(ss, username, ',');
        getline(ss, credit_str, ',');
        getline(ss, stocks_str, ',');
        shareholder *new_shareholder = new shareholder(username, stoi(credit_str));
        stringstream ss_stocks(stocks_str);
        string segment;
        while (getline(ss_stocks, segment, ';'))
        {
            if (segment == "")
                continue;
            stringstream ss_segment(segment);
            string comp_name, count_str;
            getline(ss_segment, comp_name, ':');
            getline(ss_segment, count_str, ':');

            company *target = find_company_by_name(comp_name);
            if (target)
            {
                new_shareholder->set_free_shares(target, stoi(count_str));
            }
        }
        shareholders.push_back(new_shareholder);
    }
}
void exchange::register_user(string username, int credit)
{
    if (find_shareholder_by_name(username) != nullptr)
    {
        cout << username << " already exists." << endl;
        return;
    }
    shareholder *new_user = new shareholder(username, credit);
    shareholders.push_back(new_user);
    cout << username << " registered successfully." << endl;
}
void exchange::sell_order(string username, int shares_count, string company_name, int shares_price)
{
    shareholder *the_user = find_shareholder_by_name(username);
    company *the_company = find_company_by_name(company_name);
    if (the_user == nullptr)
    {
        cout << "Error : User (" << username << ") does not exist !" << endl;
        return;
    }
    if (the_company == nullptr)
    {
        cout << "Error : company (" << company_name << ") does not exist !" << endl;
        return;
    }
    if (the_company->is_user_in_opposite_queue(username, SELL_TYPE))
    {
        cout << username << " already has a buy order queued for " << company_name << "." << endl;
        return;
    }
    if (the_user->get_free_share_of_company(the_company) < shares_count)
    {
        cout << "Insufficient free shares." << endl;
        return;
    }
    order *match_order = the_company->match_in_opposite_queue(SELL_TYPE, shares_count, shares_price);
    if (match_order == nullptr)
    {
        add_order_to_queue(the_user, shares_count, shares_price, the_company, SELL_TYPE);
        return;
    }
    match_process(the_user, shares_count, shares_price, the_company, match_order, SELL_TYPE);
}
void exchange::buy_order(string username, int shares_count, string company_name, int shares_price)
{
    shareholder *the_user = find_shareholder_by_name(username);
    company *the_company = find_company_by_name(company_name);
    if (the_user == nullptr)
    {
        cout << "Error : User (" << username << ") does not exist !" << endl;
        return;
    }
    if (the_company == nullptr)
    {
        cout << "Error : company (" << company_name << ") does not exist !" << endl;
        return;
    }
    if (the_company->is_user_in_opposite_queue(username, BUY_TYPE))
    {
        cout << username << " already has a sell order queued for " << company_name << "." << endl;
        return;
    }
    if (the_user->get_free_credit() < (shares_price * shares_count))
    {
        cout << "Insufficient free credit." << endl;
        return;
    }
    order *match_order = the_company->match_in_opposite_queue(BUY_TYPE, shares_count, shares_price);
    if (match_order == nullptr)
    {
        add_order_to_queue(the_user, shares_count, shares_price, the_company, BUY_TYPE);
        return;
    }
    match_process(the_user, shares_count, shares_price, the_company, match_order, BUY_TYPE);
}
void exchange::cancel_order(int id)
{
    auto the_order = orders.find(id);
    if (the_order == orders.end())
    {
        cout << "Order " << id << " not found." << endl;
        return;
    }
    the_order->second->get_orderer()->free_assets(the_order->second->get_type(), the_order->second);
    the_order->second->get_company()->delete_order_from_queue(the_order->second);
    order *temp_order = the_order->second;
    orders.erase(the_order);
    delete temp_order;
    cout << "Canceled order " << id << "." << endl;
}