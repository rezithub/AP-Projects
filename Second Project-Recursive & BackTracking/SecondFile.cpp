#include <iostream>
#include <string>
using namespace std;
const char OPENBRACKET = '[';
const char CLOSEBRACKET = ']';
bool is_alpha(char c);
bool is_digit(char c);
string decode_string(const string &encoded_string, int &index);
string decode_string_helper(const string &encoded_string);
int main()
{
    string encoded_string;
    while (cin >> encoded_string)
    {
        cout << decode_string_helper(encoded_string) << endl;
    }
}
bool is_alpha(char c)
{
    return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z');
}

bool is_digit(char c)
{
    return (c >= '0' && c <= '9');
}
string decode_string(const string &encoded_string, int &index)
{
    string result = "";
    int num = 0;
    while (index < encoded_string.length())
    {
        if (is_alpha(encoded_string[index]))
        {
            result += encoded_string[index];
            index++;
        }
        else if (is_digit(encoded_string[index]))
        {
            num = num * 10 + (encoded_string[index] - '0');
            index++;
        }
        else if (encoded_string[index] == OPENBRACKET)
        {
            index++;
            string sub_string = decode_string(encoded_string, index);
            while (num != 0)
            {
                result += sub_string;
                num--;
            }
        }
        else if (encoded_string[index] == CLOSEBRACKET)
        {
            index++;
            return result;
        }
    }
    return result;
}

string decode_string_helper(const string &encoded_string)
{
    int index = 0;
    return decode_string(encoded_string, index);
}
