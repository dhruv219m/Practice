//1357. Apply Discount Every n Orders

class Cashier {
    int price[201] = {};
    int n, discount;
    int customerCount = 0;

public:
    Cashier(int n, int discount, vector<int>& products, vector<int>& prices) {
        this->n = n;
        this->discount = discount;

        for (int i = 0; i < products.size(); i++) {
            price[products[i]] = prices[i];
        }
    }

    double getBill(const vector<int>& product, const vector<int>& amount) {
        double bill = 0.0;

        for (int i = 0; i < product.size(); i++) {
            bill += price[product[i]] * amount[i];
        }

        customerCount++;

        if (customerCount % n == 0) {
            bill *= (100 - discount) / 100.0;
        }

        return bill;
    }
};
