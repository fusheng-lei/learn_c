/**
  ******************************************************************************
  * @file           : link2_test.c
  * @author         : Administrator_frank
  * @brief          : 双向链表测试，包括创建节点、插入节点、打印链表、释放链表内存
  * @attention      : None
  * @date           : 2025/1/5
  ******************************************************************************
  */
#include <stdio.h>
#include <stdlib.h>

// 定义双向链表节点结构
typedef struct DNode {
    int data;                // 存储数据
    struct DNode *next;      // 指向下一个节点的指针
    struct DNode *prev;      // 指向上一个节点的指针
} DNode;

// 创建新节点
DNode* createDNode(int data) {
    DNode *newNode = (DNode*)malloc(sizeof(DNode));
    if (newNode == NULL) {
        printf("Memory allocation failed.\n");
        exit(1);
    }
    newNode->data = data;
    newNode->next = NULL;
    newNode->prev = NULL;
    return newNode;
}

// 在双向链表末尾插入节点
void appendDList(DNode **head, int data) {
    DNode *newNode = createDNode(data);
    if (*head == NULL) {
        *head = newNode;
    } else {
        DNode *current = *head;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = newNode;
        newNode->prev = current;
    }
}

// 打印双向链表
void printDList(DNode *head) {
    DNode *current = head;
    while (current != NULL) {
        printf("%d -> ", current->data);
        current = current->next;
    }
    printf("NULL\n");
}

// 释放双向链表内存
void freeDList(DNode *head) {
    DNode *current = head;
    while (current != NULL) {
        DNode *temp = current;
        current = current->next;
        free(temp);
    }
}

int main() {
    DNode *head = NULL;

    appendDList(&head, 10);
    appendDList(&head, 20);
    appendDList(&head, 30);

    printDList(head);

    freeDList(head);

    return 0;
}