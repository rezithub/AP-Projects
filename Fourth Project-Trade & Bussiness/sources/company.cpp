
#include <iostream>
#include "company.hpp"
#include "shareholder.hpp"
#include "order.hpp"
#include "constants.hpp"
using namespace std;

string company::get_name() { return name; }
company::company(string _name, int _price)
{
    if (_price < 0)
    {
        abort();
    }
    name = _name;
    initial_price = _price;
    current_price = initial_price;
}
bool company::is_user_in_opposite_queue(string username, string queue_type)
{
    vector<order *> &queue = (queue_type == SELL_TYPE) ? shops_queue : sales_queue;
    for (order *the_order : queue)
    {
        if (the_order->get_orderer()->get_username() == username)
        {
            return true;
        }
    }
    return false;
}
void company::add_order_to_sales_queue(order *the_order)
{
    sales_queue.push_back(the_order);
}
void company::add_order_to_shop_queue(order *the_order)
{
    shops_queue.push_back(the_order);
}
order *company::match_in_opposite_queue(string queue_type, int shares_count, int shares_price)
{
    vector<order *> &queue = (queue_type == SELL_TYPE) ? shops_queue : sales_queue;
    for (auto the_order = queue.begin(); the_order != queue.end(); the_order++)
    {
        if ((*the_order)->get_price() == shares_price && (*the_order)->get_amount() == shares_count)
        {
            order *temp_order = *the_order;
            queue.erase(the_order);
            return temp_order;
        }
    }
    return nullptr;
}
void company::match_shares(order *the_order, shareholder *seller, shareholder *buyer, int shares_count, int shares_price, string type)
{
    company *the_company = the_order->get_company();
    if (type == SELL_TYPE)
    {
        seller->set_free_credit(seller->get_free_credit() + shares_price * shares_count);
        seller->set_free_shares(the_company, seller->get_free_share_of_company(the_company) - shares_count);
        buyer->set_lock_credit(buyer->get_lock_credit() - shares_price * shares_count);
        buyer->set_free_shares(the_company, buyer->get_free_share_of_company(the_company) + shares_count);
        current_price = shares_price;
    }
    if (type == BUY_TYPE)
    {
        seller->set_lock_shares(the_company, seller->get_lock_share_of_company(the_company) - shares_count);
        seller->set_free_credit(seller->get_free_credit() + shares_count * shares_price);
        buyer->set_free_shares(the_company, buyer->get_free_share_of_company(the_company) + shares_count);
        buyer->set_free_credit(buyer->get_free_credit() - shares_count * shares_price);
        current_price = shares_price;
    }
}
void company::delete_order_from_queue(order *the_order)
{
    vector<order *> &queue = the_order->get_type() == SELL_TYPE ? sales_queue : shops_queue;
    for (auto order_iterator = queue.begin(); order_iterator != queue.end(); order_iterator++)
    {
        if (*order_iterator == the_order)
        {
            queue.erase(order_iterator);
            break;
        }
    }
}
int company::get_price() { return current_price; }
void company::swap_order(order *(&order1), order *(&order2))
{
    order *temp_order = order1;
    order1 = order2;
    order2 = temp_order;
}
vector<order *> company::arrange_buy_queue(vector<order *> unarranged)
{
    for (int i = 0; i < unarranged.size(); i++)
    {
        for (int j = i + 1; j < unarranged.size(); j++)
        {
            if (unarranged[i]->get_price() < unarranged[j]->get_price())
            {
                swap_order(unarranged[i], unarranged[j]);
            }
            else if (unarranged[i]->get_price() == unarranged[j]->get_price())
            {
                if (unarranged[i]->get_id() > unarranged[j]->get_id())
                {
                    swap_order(unarranged[i], unarranged[j]);
                }
            }
        }
    }
    return unarranged;
}
void company::print_buy_queue()
{
    vector<order *> arranged_queue = arrange_buy_queue(shops_queue);
    cout << "buy queue:" << endl;
    if (arranged_queue.empty())
    {
        cout << EMPTY_STATUS << endl;
        return;
    }
    int number = 1;
    for (order *the_order : arranged_queue)
    {
        if(the_order->get_amount()==0){
            continue;
        }
        cout << number << ". Shares: " << the_order->get_amount() << " - Price: $" << the_order->get_price() << " - ID: " << the_order->get_id() << endl;
        number++;
    }
}
vector<order *> company::arrange_sell_queue(vector<order *> unarranged)
{
    for (int i = 0; i < unarranged.size(); i++)
    {
        for (int j = i + 1; j < unarranged.size(); j++)
        {
            if (unarranged[i]->get_price() > unarranged[j]->get_price())
            {
                swap_order(unarranged[i], unarranged[j]);
            }
            else if (unarranged[i]->get_price() == unarranged[j]->get_price())
            {
                if (unarranged[i]->get_id() > unarranged[j]->get_id())
                {
                    swap_order(unarranged[i], unarranged[j]);
                }
            }
        }
    }
    return unarranged;
}
void company::print_sales_queue()
{
    vector<order *> arranged_queue = arrange_sell_queue(sales_queue);
    cout << "sell queue:" << endl;
    if (arranged_queue.empty())
    {
        cout << EMPTY_STATUS << endl;
        return;
    }
    int number = 1;
    for (order *the_order : arranged_queue)
    {
        if(the_order->get_amount()==0){
            continue;
        }
        cout << number << ". Shares: " << the_order->get_amount() << " - Price: $" << the_order->get_price() << " - ID: " << the_order->get_id() << endl;
        number++;
    }
}