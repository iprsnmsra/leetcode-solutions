#include <vector>
#include <iostream>

using namespace std;

class ProductOfNumbers {
private:
    // prefix[0] = 1 sentinel; prefix[i] = product of current zero-free epoch up to i-th item
    vector<int> prefix;

public:
    ProductOfNumbers() {
        ios_base::sync_with_stdio(false);
        cin.tie(NULL);

        // Pre-allocate max stream size to avoid heap reallocation stalls
        prefix.reserve(40005);
        prefix.push_back(1);
    }

    void add(int num) {
        if (num == 0) {
            // Reset active zero-free epoch; any suffix crossing this zero evaluates to 0
            prefix.clear();
            prefix.push_back(1);
        } else {
            prefix.push_back(prefix.back() * num);
        }
    }

    int getProduct(int k) {
        const int n = static_cast<int>(prefix.size());
        // Active non-zero elements in current epoch = n - 1
        if (k >= n) {
            return 0;
        }
        return prefix[n - 1] / prefix[n - 1 - k];
    }
};