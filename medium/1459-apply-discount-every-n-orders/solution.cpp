#include <vector>
#include <iostream>

using namespace std;

class Cashier {
private:
    int price_lut[201];   // 804-byte L1-resident direct lookup table (0 heap allocations)
    int period;
    int rem;
    double discount_mult;

public:
    Cashier(int n, int discount, const vector<int>& products, const vector<int>& prices)
        : period(n), rem(n), discount_mult((100.0 - discount) * 0.01) {
        // Optimization: Fast I/O for execution supremacy
        ios_base::sync_with_stdio(false);
        cin.tie(NULL);

        const int m = static_cast<int>(products.size());
        for (int i = 0; i < m; ++i) {
            price_lut[products[i]] = prices[i];
        }
    }

    double getBill(const vector<int>& product, const vector<int>& amount) {
        const int k = static_cast<int>(product.size());
        const int* prod_ptr = product.data();
        const int* amt_ptr = amount.data();

        // Pure integer ALU dot-product accumulation (eliminates in-loop FP rounding)
        long long subtotal = 0;
        for (int j = 0; j < k; ++j) {
            subtotal += static_cast<long long>(amt_ptr[j]) * price_lut[prod_ptr[j]];
        }

        // Division-free countdown trigger (replaces % n IDIV instruction)
        if (--rem == 0) {
            rem = period;
            return subtotal * discount_mult;
        }

        return static_cast<double>(subtotal);
    }
};
