#ifndef _EXCHANGE_HPP
#define _EXCHANGE_HPP
#include <string>
#include <vector>
#include <map>



class shareholder;
class order;
class company;


class exchange
{
public:
    exchange();
    void read_companies(std::string file_path);
    void read_shareholders(std::string file_path);
    void register_user(std::string username, int credit);
    void sell_order(std::string username, int shares_count, std::string company_name, int shares_price);
    void buy_order(std::string username, int shares_count, std::string company_name, int shares_price);
    void cancel_order(int id);
    void report_portfolio(std::string username);
    void report_company(std::string company_name);
    ~exchange();

private:
    int last_order_id;
    std::vector<company *> companies;
    std::vector<shareholder *> shareholders;
    std::map<int, order *> orders;
    void match_process(shareholder *the_user, int shares_count, int shares_price, company *the_company, order *match_order, std::string deal_type);
    void add_order_to_queue(shareholder *the_user, int shares_count, int shares_price, company *the_company, std::string deal_type);
    shareholder *find_shareholder_by_name(std::string name);
    company *find_company_by_name(std::string name);
};
#endif