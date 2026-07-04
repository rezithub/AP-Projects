#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <map>
#include <algorithm>
#include <cstdlib>
using namespace std;

const string STATUS_WAREHOUSE = "warehouse";
const string STATUS_IN_TRANSIT = "in transit";
const string STATUS_DELIVERED = "delivered";
const string LOAD_ERROR = "No order could be loaded";
const string ORDER_ERROR = "Order not found";
const string TEHRAN = "Tehran";
const char COMMA = ',';
const string NOT_TRANSITED = "";

struct Truck
{
    int id;
    int capacity;
    string current_city;
    string in_transit_to;
    vector<int> orders;
};

struct Order
{
    int id;
    int weight;
    string origin;
    string destination;
    string status;
};

typedef vector<Truck> Trucks;
typedef vector<Order> Orders;
typedef Trucks::iterator TruckIter;
typedef Trucks::const_iterator ConstTruckIter;

void read_trucks(const string &filename, Trucks &trucks)
{
    ifstream file(filename);
    if (!file.is_open())
    {
        cerr << "Error: cannot open trucks file " << filename << endl;
        abort();
    }
    string line;
    getline(file, line);
    while (getline(file, line))
    {
        istringstream iss(line);
        string token;
        Truck the_truck;
        getline(iss, token, COMMA);
        the_truck.id = stoi(token);
        getline(iss, token, COMMA);
        the_truck.capacity = stoi(token);
        the_truck.current_city = TEHRAN;
        the_truck.in_transit_to = NOT_TRANSITED;
        trucks.push_back(the_truck);
    }
    file.close();
}

void read_cities(const string &filename, map<string, int> &cities_distances, vector<string> &cities)
{
    ifstream file(filename);
    if (!file.is_open())
    {
        cerr << "Error: cannot open cities file " << filename << endl;
        abort();
    }
    string line;
    getline(file, line);
    while (getline(file, line))
    {
        istringstream iss(line);
        string name;
        int distance;
        getline(iss, name, COMMA);
        iss >> distance;
        cities.push_back(name);
        cities_distances[name] = distance;
    }
    cities_distances[TEHRAN] = 0;
    file.close();
}

Order create_order(string origin_city, string destination_city, int weight, int &next_order_id)
{
    Order the_order;
    the_order.origin = origin_city;
    the_order.destination = destination_city;
    the_order.weight = weight;
    the_order.id = next_order_id;
    the_order.status = STATUS_WAREHOUSE;
    next_order_id++;
    return the_order;
}

void add_order(Orders &orders, const Order &the_order)
{
    orders.push_back(the_order);
}

void print_add_order_result(int order_id)
{
    cout << "Order " << order_id << " added" << endl;
}

void add_order_process(Orders &orders, int &next_order_id, string origin_city, string destination_city, int weight)
{
    Order the_order = create_order(origin_city, destination_city, weight, next_order_id);
    add_order(orders, the_order);
    print_add_order_result(the_order.id);
}

bool is_order_exist(int order_id, int next_order_id)
{
    return order_id < next_order_id && order_id >= 1;
}

void show_track(const Orders &orders, int order_id)
{
    for (const Order &the_order : orders)
    {
        if (the_order.id == order_id)
        {
            if (the_order.status == STATUS_WAREHOUSE)
            {
                cout << "Order " << order_id << " is currently in warehouse in " << the_order.origin << endl;
                return;
            }
            else if (the_order.status == STATUS_IN_TRANSIT)
            {
                cout << "Order " << order_id << " is in transit to " << the_order.destination << endl;
                return;
            }
            else if (the_order.status == STATUS_DELIVERED)
            {
                cout << "Order " << order_id << " is delivered to " << the_order.destination << endl;
                return;
            }
        }
    }
}

void show_track_process(const Orders &orders, int order_id, int next_order_id)
{
    if (!is_order_exist(order_id, next_order_id))
    {
        cout << ORDER_ERROR << endl;
        return;
    }
    show_track(orders, order_id);
}

TruckIter find_truck(Trucks &trucks, int truck_id)
{
    TruckIter the_truck = trucks.begin();
    while (the_truck != trucks.end())
    {
        if (the_truck->id == truck_id)
        {
            break;
        }
        ++the_truck;
    }
    if (the_truck == trucks.end())
    {
        cout << "this truck does not exist !" << endl;
        abort();
    }
    return the_truck;
}

Orders specify_possible_orders(ConstTruckIter the_truck, const Orders &orders, string destination_city)
{
    Orders the_orders;
    for (auto it = orders.begin(); it != orders.end(); ++it)
    {
        if (it->destination == destination_city && it->origin == the_truck->current_city && it->status == STATUS_WAREHOUSE)
        {
            the_orders.push_back(*it);
        }
    }
    return the_orders;
}

bool is_truck_in_origin(ConstTruckIter the_truck)
{
    return the_truck->in_transit_to == NOT_TRANSITED;
}

bool any_order_exist_for_destination(const Orders &orders, string destination_city, string origin_city)
{
    for (auto it = orders.begin(); it != orders.end(); ++it)
    {
        if (it->destination == destination_city && it->status == STATUS_WAREHOUSE && it->origin == origin_city)
        {
            return true;
        }
    }
    return false;
}

bool is_load_possible(ConstTruckIter the_truck, const Orders &orders, string destination_city)
{
    return is_truck_in_origin(the_truck) && any_order_exist_for_destination(orders, destination_city, the_truck->current_city);
}

int calculate_score(const Order &the_order, int next_order_id)
{
    return the_order.weight + (next_order_id - 1 - the_order.id) * 5;
}

void swap_order(Orders &shuffle_orders, int i, int j)
{
    Order temp_order = shuffle_orders[i];
    shuffle_orders[i] = shuffle_orders[j];
    shuffle_orders[j] = temp_order;
}

void sort_orders(Orders &shuffle_orders, int next_order_id)
{
    for (int i = 0; i < shuffle_orders.size(); ++i)
    {
        for (int j = i + 1; j < shuffle_orders.size(); ++j)
        {
            if (calculate_score(shuffle_orders[j], next_order_id) > calculate_score(shuffle_orders[i], next_order_id))
            {
                swap_order(shuffle_orders, i, j);
            }
            else if (calculate_score(shuffle_orders[j], next_order_id) == calculate_score(shuffle_orders[i], next_order_id))
            {
                if (shuffle_orders[j].id < shuffle_orders[i].id)
                {
                    swap_order(shuffle_orders, i, j);
                }
            }
        }
    }
}

void load_change_status(TruckIter the_truck, Orders &orders, string destination_city)
{
    the_truck->in_transit_to = destination_city;
    for (int id : the_truck->orders)
    {
        for (auto &the_order : orders)
        {
            if (the_order.id == id)
            {
                the_order.status = STATUS_IN_TRANSIT;
                break;
            }
        }
    }
}

bool load_order(TruckIter the_truck, Orders &orders, const Orders &possible_orders, string destination_city)
{
    int total_weight = 0;
    for (auto it = possible_orders.begin(); it != possible_orders.end(); ++it)
    {
        if (it->weight + total_weight > the_truck->capacity)
        {
            continue;
        }
        the_truck->orders.push_back(it->id);
        total_weight += it->weight;
    }
    if (the_truck->orders.size() == 0)
    {
        return false;
    }
    load_change_status(the_truck, orders, destination_city);
    sort(the_truck->orders.begin(), the_truck->orders.end());
    return true;
}

void print_load_result(ConstTruckIter the_truck)
{
    cout << "Truck " << the_truck->id << " loaded with orders:";
    string the_numbers_string;
    for (auto it = the_truck->orders.begin(); it != the_truck->orders.end(); ++it)
    {
        the_numbers_string += " " + to_string(*it);
    }
    cout << the_numbers_string << endl;
}

void load_process(Trucks &trucks, Orders &orders, int truck_id, string destination_city, int next_order_id)
{
    TruckIter the_truck = find_truck(trucks, truck_id);
    if (!is_load_possible(the_truck, orders, destination_city))
    {
        cout << LOAD_ERROR << endl;
        return;
    }
    Orders possible_orders = specify_possible_orders(the_truck, orders, destination_city);
    sort_orders(possible_orders, next_order_id);
    if (!load_order(the_truck, orders, possible_orders, destination_city))
    {
        cout << LOAD_ERROR << endl;
        return;
    }
    print_load_result(the_truck);
}

bool is_truck_empty(ConstTruckIter the_truck)
{
    return the_truck->orders.size() == 0;
}

void change_order_status_after_deliver(Orders &orders, Truck &the_truck)
{
    for (int id : the_truck.orders)
    {
        for (auto &the_order : orders)
        {
            if (the_order.id == id)
            {
                the_order.status = STATUS_DELIVERED;
                break;
            }
        }
    }
}

void change_truck_status_after_deliver(Truck &the_truck)
{
    the_truck.current_city = the_truck.in_transit_to;
    the_truck.in_transit_to = NOT_TRANSITED;
    the_truck.orders.clear();
}

void change_status_after_deliver(Truck &the_truck, Orders &orders)
{
    change_order_status_after_deliver(orders, the_truck);
    change_truck_status_after_deliver(the_truck);
}

void print_deliver_result(ConstTruckIter the_truck)
{
    cout << "Truck " << the_truck->id << " delivered orders:";
    string the_numbers_string;
    for (auto it = the_truck->orders.begin(); it != the_truck->orders.end(); ++it)
    {
        the_numbers_string += " " + to_string(*it);
    }
    cout << the_numbers_string << endl;
}

void deliver_process(Trucks &trucks, int truck_id, Orders &orders)
{
    TruckIter the_truck = find_truck(trucks, truck_id);
    if (is_truck_empty(the_truck))
    {
        cout << "No orders to deliver in truck " << truck_id << endl;
        return;
    }
    print_deliver_result(the_truck);
    change_status_after_deliver(*the_truck, orders);
}

bool has_score_calculator_conditions(const Order &the_order, string city_name)
{
    return (the_order.destination == city_name || the_order.origin == city_name) && the_order.status != STATUS_DELIVERED;
}

double calculate_city_score(const Orders &orders, const map<string, int> &cities_distances,
                            string city_name, int next_order_id)
{
    int sum_order_score = 0;
    for (const Order &the_order : orders)
    {
        if (has_score_calculator_conditions(the_order, city_name))
        {
            sum_order_score += calculate_score(the_order, next_order_id);
        }
    }
    return (double)sum_order_score / cities_distances.at(city_name);
}

void print_recommend_destination(string city_name)
{
    cout << "Recommended city: " << city_name << endl;
}

string recommend_destination(const vector<string> &cities, map<string, double> &city_scores)
{
    string city_name = cities[0];
    double max = -1;
    for (string city : cities)
    {
        if (city_scores.at(city) > max)
        {
            max = city_scores.at(city);
            city_name = city;
        }
        else if (city_scores.at(city) == max)
        {
            if (city_name > city)
            {
                city_name = city;
            }
        }
    }
    print_recommend_destination(city_name);
    return city_name;
}

Trucks trucks_in_tehran(const Trucks &trucks)
{
    Trucks result;
    for (const Truck &the_truck : trucks)
    {
        if (the_truck.current_city == TEHRAN && the_truck.in_transit_to == NOT_TRANSITED)
        {
            result.push_back(the_truck);
        }
    }
    return result;
}

int calculate_sum_of_the_weight(const Orders &orders, string origin, string destination)
{
    int sum_of_weight = 0;
    for (const Order &the_order : orders)
    {
        if (the_order.origin == origin && the_order.destination == destination && the_order.status == STATUS_WAREHOUSE)
        {
            sum_of_weight += the_order.weight;
        }
    }
    return sum_of_weight;
}

Trucks enough_capacity_trucks(const Trucks &tehran_trucks, const Orders &orders, string recommend_city)
{
    Trucks answer;
    int sum_of_weight = calculate_sum_of_the_weight(orders, TEHRAN, recommend_city);
    for (auto the_truck = tehran_trucks.begin(); the_truck != tehran_trucks.end(); ++the_truck)
    {
        if (the_truck->capacity >= sum_of_weight)
        {
            answer.push_back(*the_truck);
        }
    }
    return answer;
}

int remaining_capacity(int capacity, int load_weight)
{
    return capacity - load_weight;
}

Truck find_minimum_capacity_remaining(const Trucks &trucks, int sum_of_weight)
{
    int min = remaining_capacity(trucks[0].capacity, sum_of_weight);
    Truck recommended_truck = trucks[0];
    for (const Truck &the_truck : trucks)
    {
        if (remaining_capacity(the_truck.capacity, sum_of_weight) < min)
        {
            min = remaining_capacity(the_truck.capacity, sum_of_weight);
            recommended_truck = the_truck;
        }
        else if (remaining_capacity(the_truck.capacity, sum_of_weight) == min)
        {
            if (the_truck.id < recommended_truck.id)
            {
                recommended_truck = the_truck;
            }
        }
    }
    return recommended_truck;
}

Truck specify_recommended_truck(const Trucks &trucks, const Orders &orders, string recommend_city)
{
    if (trucks.empty())
    {
        cerr << "Error: No available truck for recommendation." << endl;
        abort();
    }
    int sum_of_weight = calculate_sum_of_the_weight(orders, TEHRAN, recommend_city);
    Truck recommended_truck = find_minimum_capacity_remaining(trucks, sum_of_weight);
    return recommended_truck;
}

void print_recommended_truck(int truck_id)
{
    cout << "Recommended truck: " << truck_id << endl;
}

void recommend_truck(const Trucks &trucks, const Orders &orders, string recommend_city)
{
    Trucks tehran_trucks = trucks_in_tehran(trucks);
    Trucks filtred_trucks = enough_capacity_trucks(tehran_trucks, orders, recommend_city);
    Truck recommended_truck = specify_recommended_truck(filtred_trucks, orders, recommend_city);
    print_recommended_truck(recommended_truck.id);
}

void recommend_process(const Trucks &trucks, const Orders &orders, const map<string, int> &cities_distances, const vector<string> &cities,
                       map<string, double> &city_scores, int next_order_id)
{
    for (string city : cities)
    {
        city_scores[city] = calculate_city_score(orders, cities_distances, city, next_order_id);
    }
    string recommend_city = recommend_destination(cities, city_scores);
    recommend_truck(trucks, orders, recommend_city);
}

int calculate_cost(int distance, int weight)
{
    return distance * weight;
}

int calculate_income(const Orders &orders, const map<string, int> &cities_distances, map<int, int> &each_order_cost)
{
    int total_income = 0;
    for (const Order &the_order : orders)
    {
        if (the_order.status == STATUS_DELIVERED)
        {
            if (the_order.origin == TEHRAN)
            {
                total_income += calculate_cost(cities_distances.at(the_order.destination), the_order.weight);
                each_order_cost[the_order.id] = calculate_cost(cities_distances.at(the_order.destination), the_order.weight);
            }
            else if (the_order.destination == TEHRAN)
            {
                total_income += calculate_cost(cities_distances.at(the_order.origin), the_order.weight);
                each_order_cost[the_order.id] = calculate_cost(cities_distances.at(the_order.origin), the_order.weight);
            }
        }
    }
    return total_income;
}

void print_delivered_orders(const map<int, int> &each_order_cost)
{
    cout << "Delivered orders:" << endl;
    for (auto it = each_order_cost.begin(); it != each_order_cost.end(); ++it)
    {
        cout << it->first << " " << it->second << endl;
    }
}

void print_total_income(int total_income)
{
    cout << "Total income: " << total_income << endl;
}

void financial_report_process(const Orders &orders, const map<string, int> &cities_distances)
{
    map<int, int> each_order_cost;
    int total_income = calculate_income(orders, cities_distances, each_order_cost);
    print_total_income(total_income);
    print_delivered_orders(each_order_cost);
}
void execute_add_order_process(Orders &orders, int &next_order_id)
{
    string origin_city;
    string destination_city;
    int weight;
    cin >> origin_city >> destination_city >> weight;
    add_order_process(orders, next_order_id, origin_city, destination_city, weight);
}
void execute_track_process(Orders &orders, int &next_order_id)
{
    int order_id;
    cin >> order_id;
    show_track_process(orders, order_id, next_order_id);
}
void execute_load_process(Trucks &trucks, Orders &orders, int &next_order_id)
{
    int truck_id;
    string destination_city;
    cin >> truck_id >> destination_city;
    load_process(trucks, orders, truck_id, destination_city, next_order_id);
}
void execute_deliver_process(Trucks &trucks, Orders &orders)
{
    int truck_id;
    cin >> truck_id;
    deliver_process(trucks, truck_id, orders);
}
void handle_commands(Trucks &trucks, vector<string> &cities, map<string, int> &cities_distances)
{
    map<string, double> city_scores;
    Orders orders;
    string command;
    int next_order_id = 1;
    while (cin >> command)
    {
        if (command == "add_order")
        {
            execute_add_order_process(orders, next_order_id);
        }
        else if (command == "track")
        {
            execute_track_process(orders, next_order_id);
        }
        else if (command == "load")
        {
            execute_load_process(trucks, orders, next_order_id);
        }
        else if (command == "deliver")
        {
            execute_deliver_process(trucks, orders);
        }
        else if (command == "recommend")
        {
            recommend_process(trucks, orders, cities_distances, cities, city_scores, next_order_id);
        }
        else if (command == "financial_report")
        {
            financial_report_process(orders, cities_distances);
        }
    }
}

int main(int argc, char *argv[])
{
    if (argc != 3)
    {
        cerr << "Usage: " << argv[0] << " ENTER <trucks.csv> <cities.csv>" << endl;
        return -1;
    }
    Trucks trucks;
    vector<string> cities;
    map<string, int> cities_distances;
    read_trucks(argv[1], trucks);
    read_cities(argv[2], cities_distances, cities);
    handle_commands(trucks, cities, cities_distances);
    return 0;
}