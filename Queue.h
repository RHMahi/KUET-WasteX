#ifndef QUEUE_H
#define QUEUE_H

#include<iostream>
#include<string>
#include<vector>
#include"UI.h"
using namespace std;

class Queue{
public:
    vector<string> data;
    int frontIndex;
    int rearIndex;
    int count;
    Queue() : data(100)
    {
        frontIndex=0;
        rearIndex=-1;
        count=0;
    }
    bool isEmpty()
    {
        return count==0;
    }
    bool isFull()
    {
        return count==(int)data.size();
    }
    // Doubles the space and puts the front back at index 0.
    void grow()
    {
        vector<string> bigger(data.size()*2);
        for(int i=0;i<count;i++)
            bigger[i]=data[(frontIndex+i)%(int)data.size()];
        data=bigger;
        frontIndex=0;
        rearIndex=count-1;
    }
    void enqueue(string value)
    {
        if(isFull())
            grow();
        rearIndex=(rearIndex+1)%(int)data.size();
        data[rearIndex]=value;
        count++;
    }
    string dequeue()
    {
        if(isEmpty())
            return "";
        string value=data[frontIndex];
        frontIndex=(frontIndex+1)%(int)data.size();
        count--;
        return value;
    }
    string front()
    {
        if(isEmpty())
            return "";
        return data[frontIndex];
    }
    void display()
    {
        cout<<"Queue (front to rear): ";
        if(isEmpty())
        {
            cout<<"Empty\n";
            return ;
        }
        for(int i=0;i<count;i++)
            cout<<data[(frontIndex+i)%(int)data.size()]<<" ";
        cout<<endl;
    }
};

#endif