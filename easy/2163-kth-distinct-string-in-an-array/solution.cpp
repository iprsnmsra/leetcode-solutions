#include <vector>
#include <string>
#include <cstdint>
#include <iostream>

using namespace std;

class Solution {
private:
    // Bijective packing for lowercase strings of length [1..5] into 25 bits (0 reserved for empty)
    static inline uint32_t pack(const string& s) {
        uint32_t key = 0;
        for (char c : s) {
            key = (key << 5) | static_cast<uint32_t>(c - 'a' + 1);
        }
        return key;
    }

public:
    string kthDistinct(const vector<string>& arr, int k) {
        // Optimization: Fast I/O for execution supremacy
        ios_base::sync_with_stdio(false);
        cin.tie(NULL);

        constexpr uint32_t CAP = 2048;          // Power of 2, load factor <= 1000/2048 (~0.49)
        constexpr uint32_t MASK = CAP - 1;

        uint32_t keys[CAP] = {0};               // 8 KB on stack
        uint8_t  cnt[CAP]  = {0};               // 2 KB on stack (0=empty, 1=distinct, 2=duplicate)
        uint32_t packed[1000];                  // 4 KB cache of packed keys for Pass 2

        const int n = static_cast<int>(arr.size());

        // Pass 1: Pack strings and populate stack-resident open-addressing table
        for (int i = 0; i < n; ++i) {
            const uint32_t key = pack(arr[i]);
            packed[i] = key;

            uint32_t idx = (key * 2654435761u) >> 21;
            while (keys[idx] != 0 && keys[idx] != key) {
                idx = (idx + 1) & MASK;
            }
            keys[idx] = key;
            if (cnt[idx] < 2) {
                ++cnt[idx];
            }
        }

        // Pass 2: Preserve input order with immediate early-exit on kth distinct string
        for (int i = 0; i < n; ++i) {
            const uint32_t key = packed[i];
            uint32_t idx = (key * 2654435761u) >> 21;
            while (keys[idx] != key) {
                idx = (idx + 1) & MASK;
            }
            if (cnt[idx] == 1 && --k == 0) {
                return arr[i];
            }
        }

        return "";
    }
};