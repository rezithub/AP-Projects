#include <iostream>
using namespace std;
#include "exchange.hpp"
#include "commandhandler.hpp"
int main(int argc, char *argv[])
{
    if (argc < 3)
    {
        cout << "Error : input users & companies file please !" << endl;
        return 1;
    }
    exchange ut_trade;
    ut_trade.read_companies(argv[1]);
    ut_trade.read_shareholders(argv[2]);
    command_handler(ut_trade);
    return 0;
}