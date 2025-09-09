#pragma once
#include <iostream>
#include <vector>
#include<ctime>

#include<sstream>
#include "hash_header.hpp"
using namespace std;
class TreeNode

{
    public:
    int version_id;
    string content;
    string message; // Empty if not a snapshot
    time_t created_timestamp;
    time_t snapshot_timestamp; // Null if not a snapshot
    TreeNode *parent;
    vector<TreeNode *> children;
    //[0]-i am giving time in contructor, for creating but will snapshot later.seems right as of now. making snapshot time as -1 to check later whether it has been snapshotted.
   
    TreeNode();
    TreeNode(int vid, string cont, string msg, TreeNode* par = nullptr) ;
    TreeNode(string cnt,string ms="");
    


}; 
class file{
    public:
    TreeNode* root; 
    TreeNode* active_version;
    hashmap<int,TreeNode*> version_map;
    time_t last_modified_time;
    int total_versions;
    
    
    file();
};




void createfile(string filename);
bool issnapshot(TreeNode* node);
void insertdata(string filename,string contentnew);
void snapshot(string filename,string messagenew);
void readfile(string filename);
void updatedata(string filename,string contentnew);
void rollback(string filename,int version_id=-1);
void history(string filename);
// void listRecentFiles(int num);
// void listBiggestTrees(int num);

extern hashmap<string, file*> allfiles;
