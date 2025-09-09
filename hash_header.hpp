#include <iostream>
#pragma once
#include <vector>
#include <string>
#include "header.hpp"
using namespace std;
class file;
template <typename A, typename B>
class hashmap;
class TreeNode;

template <typename A, typename B>
class hashnode
{
    A key;
    B value;
    hashnode *next;
    template <typename A1, typename B1>
    friend class hashmap;

public:
    hashnode(A key1, B value1)
    {
        key = key1;
        value = value1;
        next = nullptr;
    };
};
template <typename A, typename B>
class hashmap
{
    vector<hashnode<A, B> *> bucket;
    int size;
    int capacity;
    int hashing_function(string key)
    {
        long long hashing_val = 0;
        for (auto i : key)
        {
            hashing_val += i;
        }
        return hashing_val % capacity;
    };
    int hashing_function(int key)
    {
        return key % capacity;
    }


public:
    hashmap(int cap1 = 25)
    {
        capacity = cap1;
        size = 0;
        bucket = vector<hashnode<A, B> *>(capacity, nullptr);
    };
    ~hashmap()
    {
        for (int i = 0; i < capacity; i++)
        {
            hashnode<A, B> *temp = bucket[i];
            while (temp != nullptr)
            {
                hashnode<A, B> *t1 = temp;
                temp = temp->next;

                delete (t1);
            }
        }
    };
    void insert(A key1, B value1)
    {
        int index = hashing_function(key1);
        hashnode<A, B> *temp = bucket[index];
        hashnode<A, B> *newnode = new hashnode<A, B>(key1, value1);
        newnode->next = temp;
        bucket[index] = newnode;
    };
    B get(A key1)
    {
        int index = hashing_function(key1);
        hashnode<A, B> *temp = bucket[index];
        while (temp != nullptr)
        {   
            if (temp->key == key1)
            {
                return temp->value;
            }
            temp = temp->next;
        }
        throw out_of_range("KEY NOT FOUND");
    }

    //Get all key values in a vector.
    vector<A> getAllValues()
    {

        vector<A> values;
        for (int i = 0; i < capacity; ++i)
        {
            hashnode<A, B> *current = bucket[i];
            while (current != nullptr)
            {

                values.push_back(current->key);

                current = current->next;
            }
        }

        return values;
    }
};
