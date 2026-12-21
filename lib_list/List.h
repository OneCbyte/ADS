#include <cstddef>
#include <stdexcept>

template <class T>
struct TNode {
  T data;
  TNode* next;
  explicit TNode(const T& value = T(), TNode* next_node = nullptr);
  // ПЕРЕД ЗАЧЕТОМ ДОБАВАЬ СЮДДА ИТЕРАТОР А ТО НЕ СЧИТАЕТСЯ ЗА ПОЛНУЮ РАБОТУ
};

template <class T>
class List {
 private:
  TNode<T>* _head;
  TNode<T>* _tail;
  size_t _size;

 public:
  List();
  List(const List& other);
  List& operator=(const List& other);
  ~List();

  void push_front(const T& value);
  void push_back(const T& value);
  void pop_front();
  void pop_back();

  T& front();
  const T& front() const;
  T& back();
  const T& back() const;

  size_t size() const;
  bool empty() const;
  void clear();
};
