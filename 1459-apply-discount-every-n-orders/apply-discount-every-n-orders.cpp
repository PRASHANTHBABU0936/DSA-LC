class Cashier {
    int n, discount, count;
    int price[201];

public:
    Cashier(int n, int discount, vector<int>& products, vector<int>& prices)
        : n(n), discount(discount), count(0) {
        for (int i = 0; i < (int)products.size(); i++)
            price[products[i]] = prices[i];
    }

    double getBill(vector<int> product, vector<int> amount) {
        count++;
        long long bill = 0;
        for (int i = 0; i < (int)product.size(); i++)
            bill += (long long)price[product[i]] * amount[i];

        if (count % n == 0)
            return bill * (100 - discount) / 100.0;
        return (double)bill;
    }
};