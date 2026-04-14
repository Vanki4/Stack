#include "StackImplementation.h"

void VectorStack::push(const ValueType& value) {
       vec.pushBack(value);
}

void VectorStack::pop() {
	vec.popBack();
}

const ValueType& VectorStack::top() const {
       return vec[vec.size()-1];
}

bool VectorStack::isEmpty() const {
	return vec.size()==0;
}

size_t VectorStack::size() const {
	return vec.size();
}

IStackImplementation* VectorStack::clone() const {
	return new VectorStack(*this);
}

void ListStack::push(const ValueType& value) {
       mass.push_back(value);
}

void ListStack::pop() {
        mass.pop_back();
}

const ValueType& ListStack::top() const {
       return mass.back().val;
}   
    
bool ListStack::isEmpty() const {
        return mass.empty();
}   
    
size_t ListStack::size() const {
        return mass.size();
}   
    
IStackImplementation* ListStack::clone() const {
        return new ListStack(*this);
}
