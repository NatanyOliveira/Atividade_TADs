#include "Sequence.h"
#include <string>


Sequence::Sequence()
{
    first = NULL;
    this->quantity = 0;
}

Sequence::~Sequence()
{
    // Desalocamos todos os nós para evitar vazamento de memória.
    Node<std::string>* curr = first;
    while(curr!=NULL)
    {
        Node<std::string>* aux = curr;
        curr = curr->getNext();
        delete aux;
    }
}

/**
 Returns the i-th element in this sequence.
 */
std::string Sequence::get(int i)
{
    // Índices começam em 1.
    // Se `i` < 1 ou a lista estiver vazia, retornamos string vazia ("resultado inválido").
    if(i < 1 || first == NULL) return std::string();
    
    Node<std::string>* curr = first;
    int counter = 1;
    
    while( curr!= NULL && counter < i )
    {
        curr = curr->getNext();
        counter++;
    }
    
    // Se acabamos a lista antes de chegar em i, também retornamos vazio.
    if(curr==NULL) return std::string();
    return curr->getValue();
}

/**
 Inserts the element in this sequence.
 After inserting, the element must be in the i-th position.
 */
void Sequence::insert(int i, std::string element)
{
    // posição 1-based
    if(i <= 1)
    {
        insertBegin(element);
        return;
    }

    // Se a lista estiver vazia ou `i` for maior que o tamanho atual,
    // colocamos no final para manter coerência.
    if(first == NULL || i > this->quantity) // insere no fim se maior que tamanho atual
    {
        insertEnd(element);
        return;
    }
    
    // insere no meio (i entre 2 e quantity)
    Node<std::string>* prev = first;
    int counter = 1;
    while(prev != NULL && counter < i-1)
    {
        prev = prev->getNext();
        counter++;
    }
    
    // prev é nó na posição i-1
    if(prev == NULL)
    {
        insertEnd(element);
        return;
    }
    
    // Encadeamos o novo nó entre `prev` e `prev->next`.
    Node<std::string>* node = new Node<std::string>(element);
    node->setNext(prev->getNext());
    prev->setNext(node);
    this->quantity++;
}

/**
 Inserts the element in the begin of this sequence.
 After inserting, the element will be the first in the sequence.
 */
void Sequence::insertBegin(std::string element)
{
    // Inserção no começo: novo nó aponta para o antigo `first` e vira o novo `first`.
    Node<std::string>* node = new Node<std::string>(element);
    
    if( first != NULL )
    {
        node->setNext( first );
    }
    
    first = node;
    
    this->quantity++;
}

/**
 Inserts the element in the end position of this sequence.
 After inserting, the element will be the last in the sequence.
 */
void Sequence::insertEnd(std::string element)
{
    // Inserção no fim: percorremos até o último e anexamos o novo nó.
    Node<std::string>* node = new Node<std::string>(element);
    this->quantity++;
    
    if(first == NULL)
    {
        first = node;
        return;
    }
    
    Node<std::string>* curr = first;
    
    while( curr->getNext()!= NULL )
    {
        curr = curr->getNext();
    }
    
    curr->setNext(node);
}

/**
 Removes the element in the i-th position of this sequence.
 Returns the removed element.
 */
std::string Sequence::remove(int i)
{
    // Remoção genérica por índice 1-based.
    if(first == NULL || i < 1) return std::string();
    
    if(i == 1)
    {
        return removeBegin();
    }
    
    Node<std::string>* prev = first;
    int counter = 1;
    while(prev != NULL && counter < i-1)
    {
        prev = prev->getNext();
        counter++;
    }
    
    if(prev == NULL) return std::string();
    
    Node<std::string>* toDelete = prev->getNext();
    if(toDelete == NULL) return std::string();
    
    // Bypass do nó alvo e liberação de memória.
    prev->setNext( toDelete->getNext() );
    std::string result = toDelete->getValue();
    delete toDelete;
    this->quantity--;
    return result;
}

/**
 Removes the first element in this sequence.
 Returns the removed element.
 */
std::string Sequence::removeBegin()
{
    // Avançamos o `first` e removemos o antigo primeiro nó.
    if(first == NULL) return std::string();
    
    Node<std::string>* toDelete = first;
    
    first = first->getNext();
    
    std::string result = toDelete->getValue();
    delete toDelete;
    this->quantity--;
    return result;
}

/**
 Removes the last element in this sequence.
 Returns the removed element.
 */
std::string Sequence::removeEnd()
{
    // Percorremos até o último acompanhando o `prev`.
    if(first == NULL)
    {
        return std::string();
    }
    
    Node<std::string>* curr = first;
    Node<std::string>* prev = NULL;
    
    while( curr->getNext()!= NULL )
    {
        prev = curr;
        curr = curr->getNext();
    }
    
    if(prev == NULL)
    {
        return removeBegin();
    }
    
    //    Node<std::string>* cNext = curr->getNext();
    prev->setNext(NULL);
    
    std::string result = curr->getValue();
    delete curr;
    this->quantity--;
    return result;
}

Node<std::string>* Sequence::getFirst()
{
    // Getter simples usado apenas para depuração/inspeção.
    return this->first;
}

void Sequence::print(void)
{
  
    // Função utilitária para imprimir a sequência do início ao fim.
    Node<std::string> *n = this->first;
    while(n!=nullptr)
    {
        std::cout << n->getValue() << " ";
        n = n->getNext();
    }
    std::cout << std::endl;
}

bool Sequence::isEmpty()
{
    // Vazio se a quantidade for 0.
    return this->getQuantity()==0;
}

int Sequence::getQuantity()
{
    // Retorna o número de elementos atualmente armazenados.
    return this->quantity;
}
