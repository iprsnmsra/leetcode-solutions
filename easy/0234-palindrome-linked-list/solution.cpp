#include <iostream>

using namespace std;

/**
 * Definition for singly-linked list.
 * struct ListNode {
 *     int val;
 *     ListNode *next;
 *     ListNode() : val(0), next(nullptr) {}
 *     ListNode(int x) : val(x), next(nullptr) {}
 *     ListNode(int x, ListNode *next) : val(x), next(next) {}
 * };
 */

class Solution {
public:
    bool isPalindrome(ListNode* head) {
        ios_base::sync_with_stdio(false);
        cin.tie(NULL);

        if (!head || !head->next) {
            return true;
        }

        ListNode* slow = head;
        ListNode* fast = head;
        ListNode* prev = nullptr;

        while (fast && fast->next) {
            fast = fast->next->next;
            ListNode* nxt = slow->next;
            slow->next = prev;
            prev = slow;
            slow = nxt;
        }

        ListNode* p1 = prev;
        ListNode* p2 = fast ? slow->next : slow;
        ListNode* tail = fast ? slow : p2;
        bool ok = true;

        while (p1) {
            if (p1->val != p2->val) {
                ok = false;
            }
            p2 = p2->next;

            ListNode* nxt = p1->next;
            p1->next = tail;
            tail = p1;
            p1 = nxt;
        }

        return ok;
    }
};