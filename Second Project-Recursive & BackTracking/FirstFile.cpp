#include <iostream>
#include <string>
using namespace std;
void print_palindrome_result(const string &target_string);
bool is_palindrome(const string &target_string, int left, int right);
bool is_letter(char c);
char to_lower(char c);
int main()
{
    int number_of_words;
    cin >> number_of_words;
    cin.ignore(10000, '\n');
    for (int i = 0; i < number_of_words; i++)
    {
        string target_string;
        getline(cin, target_string);
        print_palindrome_result(target_string);
    }
}
char to_lower(char c)
{
    if (c >= 'A' && c <= 'Z')
    {
        c = c - ('A' - 'a');
    }
    return c;
}
bool is_letter(char c)
{
    if (to_lower(c) < 'a' || to_lower(c) > 'z')
    {
        return false;
    }
    return true;
}
bool is_palindrome(const string &target_string, int left, int right)
{
    if (left > right)
    {
        return true;
    }
    if (!is_letter(target_string[right]))
    {
        return is_palindrome(target_string, left, right - 1);
    }
    if (!is_letter(target_string[left]))
    {
        return is_palindrome(target_string, left + 1, right);
    }
    if (to_lower(target_string[left]) != to_lower(target_string[right]))
    {
        return false;
    }
    return is_palindrome(target_string, left + 1, right - 1);
}
void print_palindrome_result(const string &target_string)
{
    if (is_palindrome(target_string, 0, target_string.length() - 1))
    {
        cout << "yes" << endl;
    }
    else
    {
        cout << "no" << endl;
    }
}