#include <iostream>
#include "header.hpp"
#include "hash_header.hpp"
#include "heap_header.hpp"
#include <vector>
#include<ctime>
using namespace std;


TreeNode::TreeNode(){
   
        version_id=0;
        content="";
        message="";
        time_t current_time = time(nullptr);
        created_timestamp = current_time;
        snapshot_timestamp= current_time;
        parent = nullptr;
}

TreeNode::TreeNode(int given_versionid, string cont, string msg, TreeNode* par) {
        version_id = given_versionid;
        content = cont;
        message = msg;
        created_timestamp = time(0);   // current time
        snapshot_timestamp = -1;        // default = not a snapshot
        parent = par;}
TreeNode::TreeNode(string cnt,string ms){
        version_id=0;
        content = cnt;
        message = ms;
        created_timestamp= time(0);
        snapshot_timestamp = -1; 
        parent = nullptr; 

    }

file::file(){
        root = new TreeNode();
        active_version= root;
        total_versions= 1;
        version_map.insert(0,root);
    }


hashmap<string,file*> allfiles;

heap<string> Modification_Time_Heap([](string a, string b) {
    file* a1 = allfiles.get(a);
    file* b1 = allfiles.get(b);
    return a1->last_modified_time > b1->last_modified_time;
});


heap<string> Version_Count_Heap([](string a, string b) {
    file* a1 = allfiles.get(a);
    file* b1 = allfiles.get(b);
    return a1->total_versions > b1->total_versions;

});

//Function to rebuild heaps when we modify files or increase version count.
// I chose to do this as this is more efficient than looking up the specific node in which change is there and then heapify it.
void Rebuild_Heaps() {
    Modification_Time_Heap.clear();
    Version_Count_Heap.clear();
    vector<string> temp = allfiles.getAllValues();
    for (auto i : temp){
        Modification_Time_Heap.insert(i);
        Version_Count_Heap.insert(i);

    }
}
void Rebuild_Heap_Modif() {
    Modification_Time_Heap.clear();    
    vector<string> temp = allfiles.getAllValues();
    for (auto i : temp){
        Modification_Time_Heap.insert(i);
    }
}
void Rebuild_Heap_Version() {
    Version_Count_Heap.clear();    
    vector<string> temp = allfiles.getAllValues();
    for (auto i : temp){
        Version_Count_Heap.insert(i);
    }}


void createfile(string filename){
    file* new_file_pointer = new file();
    allfiles.insert(filename,new_file_pointer);
    //root is not initialized hence set to nullptr
    new_file_pointer->root->message = "version 0 has been snapshotted";
    new_file_pointer->root->snapshot_timestamp=time(nullptr);
    new_file_pointer->last_modified_time= new_file_pointer->root->snapshot_timestamp;
    // new_file_pointer->version_map.insert(0,new_file_pointer->root);
    // Add the new file to our analytics heaps.
    Modification_Time_Heap.insert(filename);
    Version_Count_Heap.insert(filename);


}
bool issnapshot(TreeNode* node){
    return (node->snapshot_timestamp!=-1);
    
}


void insertdata(string filename,string contentnew){
    file* filepointer= allfiles.get(filename);
    TreeNode* curr_version= filepointer->active_version;
    if (issnapshot(curr_version)){
        //pointer to the current version;
        //TreeNode* curr_version= allfiles[filename]->active_version;
        int current_max_versionID = filepointer->total_versions;
        vector<TreeNode*>& children_vector = curr_version->children;
        TreeNode* child = new TreeNode(contentnew);
        child->version_id=current_max_versionID;
        child->parent = curr_version;
        filepointer->active_version=child;
        children_vector.push_back(child);
        (filepointer->total_versions)++;
        filepointer->last_modified_time = child->created_timestamp;
        (filepointer->version_map).insert(current_max_versionID,child);
        Rebuild_Heaps();
        
        
    }
    else{
        curr_version->content+=contentnew;
        filepointer->last_modified_time = time(nullptr);
        Rebuild_Heap_Modif();
    }
}

void snapshot(string filename,string snapshot_messsage){
    file* filepointer= allfiles.get(filename);
    TreeNode* curr_version= filepointer->active_version;
    curr_version->snapshot_timestamp=time(nullptr);
    curr_version->message=snapshot_messsage;
    filepointer->last_modified_time=curr_version->snapshot_timestamp;
    Rebuild_Heap_Modif();
}

void readfile(string filename){
    file* filepointer= allfiles.get(filename);
    TreeNode* curr_version= filepointer->active_version;
    string curr_version_content = curr_version->content;
    cout<<curr_version_content;
    cout<<endl;
}



void updatedata(string filename,string contentnew){
    file* filepointer= allfiles.get(filename);
    TreeNode* curr_version= filepointer->active_version;
    if (issnapshot(curr_version)){
        //pointer to the current version;
        //TreeNode* curr_version= allfiles[filename]->active_version;
        int current_max_versionID = filepointer->total_versions;
        vector<TreeNode*>& children_vector = curr_version->children;
        
        TreeNode* child = new TreeNode(contentnew);
        child->version_id=current_max_versionID+1;
        child->parent = curr_version;
        filepointer->active_version=child;
        children_vector.push_back(child);
        filepointer->total_versions++;
        filepointer->last_modified_time = child->created_timestamp;
        filepointer->version_map.insert(current_max_versionID+1,child);
        Rebuild_Heaps();
        
        
    }
    else{
        curr_version->content=contentnew;
        filepointer->last_modified_time = time(nullptr);
        Rebuild_Heap_Modif();
    }
}
void rollback(string filename, int version_id){
    file* filepointer= allfiles.get(filename);
    if (version_id==-1){
        TreeNode* curr_active_version = filepointer->active_version;
        TreeNode* parent_curr_active_version = curr_active_version->parent;
        if (parent_curr_active_version) filepointer->active_version= parent_curr_active_version;
        else {
            cout<<"You are at the root node already"<<endl<<"Pointer is set to root node";
        }

    }
    else{
        
        TreeNode* new_active_version_node = (filepointer->version_map).get(version_id);
        filepointer->active_version= new_active_version_node;
    }

    
    

}


void history(string filename){
    
    file* filepointer= allfiles.get(filename);
    //initiate temp with current active file version
    TreeNode* curr_active_version = filepointer->active_version;
    TreeNode* temp = curr_active_version->parent;
    while (temp!=nullptr){
        if (issnapshot(temp)){
            cout<<temp->version_id<<endl;
            cout<<temp->message<<endl;
            time_t snapshot_time = temp->snapshot_timestamp;
            char buffer[26];           
            ctime_r(&snapshot_time, buffer);       
            string snapshot_time_str(buffer);
            snapshot_time_str.pop_back();
            cout<<snapshot_time_str<<endl;
        }
        temp = temp->parent;


    }

}



