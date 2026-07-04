#ifndef _SHAREHOLDER_HPP
#define _SHAREHOLDER_HPP

#include <string>
#include <map>
#include <vector>



class company;
class order;

class shareholder
{
public:
    shareholder(std::string _username, int _free_credit);
    void set_free_shares(company *the_company, int shares);
    void set_lock_shares(company *the_company, int shares);
    std::string get_username();
    void set_free_credit(int _credit);
    void set_lock_credit(int _credit);
    int get_free_credit();
    int get_lock_credit();
    void locker(int shares_count, int shares_price, company *the_company, std::string type);
    int get_free_share_of_company(company *the_company);
    int get_lock_share_of_company(company *the_company);
    void free_assets(std::string deal_type, order *the_order);
    int calculate_total_free_assets();
    void print_shares(std::string share_type);

private:
    std::string username;
    int free_credit;
    int locked_credit;
    std::map<company *, int> free_shares;
    std::map<company *, int> locked_shares;
    company *find_company(std::string name, const std::map<company *, int> &shares);
    std::vector<std::string> arranged_companies(const std::map<company *, int>& shares);
};
#endif