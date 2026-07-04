#include "commandhandler.hpp"
#include <iostream>

using namespace std;

void command_handler(exchange &ut_trade)
{
    string command;
    while (cin >> command)
    {
        if (command == "register")
        {
            string username;
            int credit;
            cin >> username >> credit;
            ut_trade.register_user(username, credit);
        }
        else if (command == "sell_order")
        {
            string username;
            int shares_count;
            string company_name;
            int share_price;
            cin >> username >> shares_count >> company_name >> share_price;
            ut_trade.sell_order(username, shares_count, company_name, share_price);
        }
        else if (command == "buy_order")
        {
            string username;
            int shares_count;
            string company_name;
            int share_price;
            cin >> username >> shares_count >> company_name >> share_price;
            ut_trade.buy_order(username, shares_count, company_name, share_price);
        }
        else if (command == "cancel_order")
        {
            int id;
            cin >> id;
            ut_trade.cancel_order(id);
        }
        else if (command == "report_portfolio")
        {
            string username;
            cin >> username;
            ut_trade.report_portfolio(username);
        }
        else if (command == "report_company")
        {
            string company_name;
            cin >> company_name;
            ut_trade.report_company(company_name);
        }
        else
        {
            cout << "Wrong Command !" << endl;
        }
    }
}