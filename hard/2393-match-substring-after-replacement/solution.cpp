#include <vector>
#include <string>
#include <cstdint>
#include <cstring>
#include <iostream>

using namespace std;

class Solution {
public:
    bool matchReplacement(const string& s, const string& sub, const vector<vector<char>>& mappings) {
        // Optimization: Fast I/O for execution supremacy
        ios_base::sync_with_stdio(false);
        cin.tie(NULL);

        const int n = static_cast<int>(s.size());
        const int m = static_cast<int>(sub.size());
        if (m > n) return false;

        // 1. Stack-Allocated 128x128 Direct ASCII Reachability Table (16 KB, L1-Cache Resident)
        uint8_t can_map[128][128];
        memset(can_map, 0, sizeof(can_map));

        for (int c = 0; c < 128; ++c) {
            can_map[c][c] = 1;
        }
        for (const auto& rule : mappings) {
            can_map[static_cast<uint8_t>(rule[0])][static_cast<uint8_t>(rule[1])] = 1;
        }

        // 2. Word-Parallel Bitap (Shift-Or) Mask Construction: O(128 * M)
        // Packs M <= 5000 pattern positions into W <= 79 64-bit machine words
        const int words = (m + 63) >> 6;
        vector<uint64_t> char_mask(128 * words, 0ULL);
        const uint8_t* sub_ptr = reinterpret_cast<const uint8_t*>(sub.data());

        for (int j = 0; j < m; ++j) {
            const uint8_t target_ch = sub_ptr[j];
            const int w_idx = j >> 6;
            const uint64_t bit = 1ULL << (j & 63);

            for (int c = 0; c < 128; ++c) {
                if (can_map[target_ch][c]) {
                    char_mask[c * words + w_idx] |= bit;
                }
            }
        }

        // 3. 64-Bit Word-Parallel Shift-And Sweep: O(N * ceil(M / 64))
        // Immune to adversarial "aaaa...ab" worst-case inputs (~3.9e5 word ops max)
        vector<uint64_t> state(words, 0ULL);
        const uint8_t* s_ptr = reinterpret_cast<const uint8_t*>(s.data());
        const int last_word = words - 1;
        const uint64_t match_bit = 1ULL << ((m - 1) & 63);

        for (int i = 0; i < n; ++i) {
            const uint64_t* mask_row = &char_mask[s_ptr[i] * words];
            uint64_t carry = 1ULL; // Bit 0 starts every new prefix alignment

            for (int w = 0; w < words; ++w) {
                uint64_t cur = state[w];
                uint64_t next_carry = cur >> 63;
                state[w] = ((cur << 1) | carry) & mask_row[w];
                carry = next_carry;
            }

            if (state[last_word] & match_bit) {
                return true;
            }
        }

        return false;
    }
};