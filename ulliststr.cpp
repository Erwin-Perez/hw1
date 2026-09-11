#include <cstddef>
#include <stdexcept>
#include "ulliststr.h"

ULListStr::ULListStr()
{
  head_ = NULL;
  tail_ = NULL;
  size_ = 0;
}

ULListStr::~ULListStr()
{
  clear();
}

bool ULListStr::empty() const
{
  return size_ == 0;
}

size_t ULListStr::size() const
{
  return size_;
}

// WRITE YOUR CODE HERE

void ULListStr::set(size_t loc, const std::string& val)
{
  std::string* ptr = getValAtLoc(loc);
  if(ptr == NULL){
    throw std::invalid_argument("Bad location");
  }
  *ptr = val;
}

std::string& ULListStr::get(size_t loc)
{
  std::string* ptr = getValAtLoc(loc);
  if(ptr == NULL){
    throw std::invalid_argument("Bad location");
  }
  return *ptr;
}

std::string const & ULListStr::get(size_t loc) const
{
  std::string* ptr = getValAtLoc(loc);
  if(ptr == NULL){
    throw std::invalid_argument("Bad location");
  }
  return *ptr;
}

void ULListStr::clear()
{
  while(head_ != NULL){
    Item *temp = head_->next;
    delete head_;
    head_ = temp;
  }
  tail_ = NULL;
  size_ = 0;
}

void ULListStr::push_back(const std::string& val) {

  // If the Linked List is empty (no pointers to an array exists)
  if(head_ == NULL && tail_ == NULL) {
    Item* newItem = new Item();
    head_ = newItem;
    tail_ = newItem;

    newItem->val[0] = val;

    newItem->first = 0;
    newItem->last = 1;
    size_ = 1;
  }

  // If the array has enough space
  else if(tail_->last < ARRSIZE) {

    tail_->val[tail_->last] = val;
    tail_->last ++;
    size_ ++;
  }

  // If the array is full

  else {
    Item* newItem = new Item();

    tail_->next = newItem;
    newItem->prev = tail_;
    tail_ = newItem;
    
    newItem->val[0] = val;
    newItem->first = 0;
    newItem->last = 1;

    size_ ++;
  }
}

void ULListStr::push_front(const std::string& val) {

  if(head_ == NULL && tail_ == NULL) {
    Item* newItem = new Item();
    head_ = newItem;
    tail_ = newItem;

    newItem->val[0] = val;

    newItem->first = 0;
    newItem->last = 1;
    size_ = 1;
  }

// If front array has enough space
  else if(head_->first > 0) {

    head_->val[ (head_->first - 1) ] = val;
    head_->first --;
    size_++;
  }

  else {
    Item* newItem = new Item();


    head_->prev = newItem;
    newItem->next = head_;
    head_ = newItem;


    newItem->val[ARRSIZE - 1] = val;
    newItem->first = (ARRSIZE - 1);
    newItem->last = ARRSIZE;

    size_ ++;
  }
}

 void ULListStr::pop_front() {

  if(head_ == NULL && tail_ == NULL) {
    return; 
  }

  else if(head_->last - head_->first > 1) {
    head_->first++;
    size_ --;
  }

  else { 

    Item* temp = head_;
    head_ = head_->next;
    delete temp;

    if(head_ == NULL){
      tail_ = NULL;
    }

    else {
      head_->prev = NULL; 
    }

    size_ --;
  }
 }

  void ULListStr::pop_back() {
    if(head_ == NULL && tail_ == NULL) {
      return;
    }

    else if(tail_->last - tail_->first > 1) {
      tail_->last--;
      size_--;
  }

  else {
  
    Item* temp = tail_;
    tail_ = tail_->prev;
    delete temp;

    if(tail_ == NULL){
      head_ = NULL;
    }

    else {
      tail_->next = NULL;
    }

    size_--;
  }
  }

  std::string const & ULListStr::back() const {
    return tail_->val[tail_->last - 1];
    
  }

  std::string const & ULListStr::front() const {
    return head_->val[head_->first];
  }

  std::string* ULListStr::getValAtLoc(size_t loc) const {
    Item* curr = head_;

    while(curr != NULL) {

      if(loc < (curr->last - curr->first)) {
        return &curr->val[loc + curr->first]; // memory address
      }

      else {
        loc = loc - (curr->last - curr->first);
        curr = curr->next;
      }
    }
  }

  








 






