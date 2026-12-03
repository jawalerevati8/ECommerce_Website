#include <iostream>
#include <vector>
#include <map>
#include <string>
#include<cstdlib>
#include<thread>

#include "include/httplib.h"
#include "include/json.hpp"

using namespace std;
using json = nlohmann::json;

struct Product
{
    int id;
    string name;
    double price;
};

vector<Product> products =
{
    {1, "Laptop", 55000},
    {2, "Mobile", 25000},
    {3, "Headphones", 2000},
    {4, "Keyboard", 1500},
    {5, "Mouse", 800}
};

map<int, int> cart;

json getProducts()
{
    json result = json::array();

    for (const auto& p : products)
    {
        result.push_back({
            {"id", p.id},
            {"name", p.name},
            {"price", p.price}
        });
    }

    return result;
}

json getCart()
{
    json items = json::array();
    double subtotal = 0;

    for (const auto& item : cart)
    {
        int id = item.first;
        int quantity = item.second;

        for (const auto& p : products)
        {
            if (p.id == id)
            {
                double total = p.price * quantity;
                subtotal += total;

                items.push_back({
                    {"id", p.id},
                    {"name", p.name},
                    {"price", p.price},
                    {"quantity", quantity},
                    {"total", total}
                });
            }
        }
    }

    double gst = subtotal * 0.18;

    return {
        {"items", items},
        {"subtotal", subtotal},
        {"gst", gst},
        {"grandTotal", subtotal + gst}
    };
}

int main()
{
    httplib::Server server;

    // Frontend files
    if (!server.set_mount_point("/", "../frontend"))
    {
        cerr << "Frontend folder not found!" << endl;
        return 1;
    }

    // GET Products
    server.Get("/api/products",
        [](const httplib::Request& req,
           httplib::Response& res)
        {
            res.set_content(
                getProducts().dump(),
                "application/json"
            );
        }
    );

    // GET Cart
    server.Get("/api/cart",
        [](const httplib::Request& req,
           httplib::Response& res)
        {

            res.set_content(
                getCart().dump(),
                "application/json"
            );
        }
    );

    // ADD TO CART
    server.Post("/api/cart",
        [](const httplib::Request& req,
           httplib::Response& res)
        {
            try
            {
                json data = json::parse(req.body);

                int id = data.at("id").get<int>();
                int quantity = data.value("quantity", 1);

                if (quantity <= 0)
                {
                    res.status = 400;
                    res.set_content(
                        R"({"error":"Invalid quantity"})",
                        "application/json"
                    );
                    return;
                }

                bool found = false;

                for (const auto& p : products)
                {
                    if (p.id == id)
                    {
                        found = true;
                        break;
                    }
                }

                if (!found)
                {
                    res.status = 404;
                    res.set_content(
                        R"({"error":"Product not found"})",
                        "application/json"
                    );
                    return;
                }

                {
                    cart[id] += quantity;
                }

                res.set_content(
                    R"({"message":"Product added to cart"})",
                    "application/json"
                );
            }
            catch (...)
            {
                res.status = 400;
                res.set_content(
                    R"({"error":"Invalid request"})",
                    "application/json"
                );
            }
        }
    );

    // REMOVE FROM CART
    server.Delete(R"(/api/cart/(\d+))",
        [](const httplib::Request& req,
           httplib::Response& res)
        {
            int id = stoi(req.matches[1]);


            if (cart.erase(id) == 0)
            {
                res.status = 404;
                res.set_content(
                    R"({"error":"Product not in cart"})",
                    "application/json"
                );
                return;
            }

            res.set_content(
                R"({"message":"Product removed"})",
                "application/json"
            );
        }
    );

    // CHECKOUT
    server.Post("/api/checkout",
        [](const httplib::Request& req,
           httplib::Response& res)
        {
            if (cart.empty())
            {
                res.status = 400;
                res.set_content(
                    R"({"error":"Cart is empty"})",
                    "application/json"
                );
                return;
            }

            json bill = getCart();
            cart.clear();

            bill["message"] = "Order placed successfully";

            res.set_content(
                bill.dump(),
                "application/json"
            );
        }
    );

    std::cout << "==================================" << endl;
    std::cout << " E-COMMERCE SERVER STARTED" << endl;
    std::cout << " URL: http://localhost:8080" << endl;
    std::cout << "==================================" << endl;

    const char* port_env = std::getenv("PORT");
    int port = port_env ? std::stoi(port_env) : 8080;

    if (!server.listen("0.0.0.0", port))
    {
        cerr << "Server failed to start!" << endl;
        return 1;
    }

    return 0;
}