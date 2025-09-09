#include <iostream>
#include<vector>
#include<algorithm>
#include<functional>
#include <stdexcept>
using namespace std;
class TreeNode;
class file;
template<typename T>
class heap{
    vector<T> list;
    function<bool( T,  T)> comparing_algo;
    
    void heapify_upwards(int i){
        int parent_i = (i-1)/2;
        while (i>0&&comparing_algo(list[i],list[parent_i])){
            swap(list[i],list[parent_i]);
            i = parent_i;
            parent_i = (i-1)/2;

        }

    }
    void heapify_downwards(int i ){
        int n = list.size();
        while(i<n){
            int left_child = 2*i +1;
            int right_child = left_child+1;
            int smallest = i;
            if (comparing_algo(list[left_child],list[i])&&left_child<n){
                smallest = left_child;
            }
            if (comparing_algo(list[right_child],list[i])&&right_child<n){
                smallest = right_child;
            }
            if (smallest!=i){
                swap(list[smallest],list[i]);
                i = smallest;
            }
            else break;
        }
    }
    public:

    heap(function<bool(T, T)> comparing_algo_input){
        comparing_algo=comparing_algo_input;
    }
    void insert(T new_entry){
        list.push_back(new_entry);
        heapify_upwards(list.size()-1);
    }

    T getmax(){
        if (list.empty()){
            throw std::out_of_range("Empty heap! Add files and try again!");
        }
        else{
            T max_val = list[0];
            list[0]= list.back();
            list.pop_back();
            heapify_downwards(0);
            return max_val;

        }
    }
    int size(){
        return list.size();
    }
    void clear(){
        list.clear();
    }
    

};
