/**
 * @file queue.c
 * @brief Implementation of a queue that supports FIFO and LIFO operations.
 *
 * This queue implementation uses a singly-linked list to represent the
 * queue elements. Each queue element stores a string value.
 *
 * Assignment for basic C skills diagnostic.
 * Developed for courses 15-213/18-213/15-513 by R. E. Bryant, 2017
 * Extended to store strings, 2018
 *
 * TODO: fill in your name and Andrew ID
 * @author XXX <XXX@andrew.cmu.edu>
 */

#include "queue.h"
#include "harness.h"

#include <stdlib.h>
#include <string.h>

/**
 * @brief Allocates a new queue
 * @return The new queue, or NULL if memory allocation failed
 */
queue_t *queue_new(void) {
    queue_t *q = malloc(sizeof(queue_t));
    /* What if malloc returned NULL? */
    for (int i=0; q == NULL && i<=5; i++) {
        q = malloc(sizeof(queue_t));
    }
    if (q != NULL) {
        q->head = NULL;
        q->tail = NULL;
        q->size = 0;
    }
    return q;
}

/**
 * @brief Frees all memory used by a queue
 * @param[in] q The queue to free
 */
void queue_free(queue_t *q) {
    /* How about freeing the list elements and the strings? */
    /* Free queue structure */
    if (q == NULL) {
        return;
    }
    q->tail = NULL;
    while (q->head != NULL) {
        list_ele_t *tmp = q->head;
        q->head = q->head->next;

        tmp->next = NULL;
        free(tmp->value);
        tmp->value = NULL;
        free(tmp);
        tmp = NULL;
    }
    free(q);
    q = NULL;
}

/**
 * @brief Attempts to insert an element at head of a queue
 *
 * This function explicitly allocates space to create a copy of `s`.
 * The inserted element points to a copy of `s`, instead of `s` itself.
 *
 * @param[in] q The queue to insert into
 * @param[in] s String to be copied and inserted into the queue
 *
 * @return true if insertion was successful
 * @return false if q is NULL, or memory allocation failed
 */
bool queue_insert_head(queue_t *q, const char *s) {
    /* What should you do if the q is NULL? */
    if (q == NULL) {
        return false;
    }

    list_ele_t *newh;
    newh = (list_ele_t*)malloc(sizeof(list_ele_t));
    for (int i=0; newh == NULL && i<=5; i++) {
        newh = (list_ele_t*)malloc(sizeof(list_ele_t));
    }
    if (newh == NULL) {
        return false;
    }

    /* Don't forget to allocate space for the string and copy it */
    /* What if either call to malloc returns NULL? */
    newh->value = (char*)malloc(sizeof(*s) * (strlen(s) + 1));
    for (int i=0; newh->value == NULL && i<=5; i++) {
        newh->value = (char*)malloc(sizeof(*s) * (strlen(s) + 1));
    }
    if (newh->value == NULL) {
        free(newh);
        newh = NULL;
        return false;
    }
    strcpy(newh->value, s);

    newh->next = q->head;
    q->head = newh;
    q->size++;
    if (q->tail == NULL) {
        q->tail = newh;
    }
    return true;
}

/**
 * @brief Attempts to insert an element at tail of a queue
 *
 * This function explicitly allocates space to create a copy of `s`.
 * The inserted element points to a copy of `s`, instead of `s` itself.
 *
 * @param[in] q The queue to insert into
 * @param[in] s String to be copied and inserted into the queue
 *
 * @return true if insertion was successful
 * @return false if q is NULL, or memory allocation failed
 */
bool queue_insert_tail(queue_t *q, const char *s) {
    /* You need to write the complete code for this function */
    /* Remember: It should operate in O(1) time */
    list_ele_t *newh;
    if (q == NULL) {
        return false;
    }
    newh = (list_ele_t*)malloc(sizeof(list_ele_t));
    for (int i=0; newh == NULL && i<=5; i++) {
        newh = (list_ele_t*)malloc(sizeof(list_ele_t));
    }
    if (newh == NULL) {
        return false;
    }
    newh->value = (char*)malloc(sizeof(*s) * (strlen(s) + 1));
    for (int i=0; newh->value == NULL && i<=5; i++) {
        newh->value = (char*)malloc(sizeof(*s) * (strlen(s) + 1));
    }
    if (newh->value == NULL) {
        free(newh);
        newh = NULL;
        return false;
    }
    strcpy(newh->value, s);
    newh->next = NULL;
    if (q->tail == NULL) {
        q->head = newh;
    } else {
        q->tail->next = newh;
    }
    q->tail = newh;
    q->size++;
    return true;
}

/**
 * @brief Attempts to remove an element from head of a queue
 *
 * If removal succeeds, this function frees all memory used by the
 * removed list element and its string value before returning.
 *
 * If removal succeeds and `buf` is non-NULL, this function copies up to
 * `bufsize - 1` characters from the removed string into `buf`, and writes
 * a null terminator '\0' after the copied string.
 *
 * @param[in]  q       The queue to remove from
 * @param[out] buf     Output buffer to write a string value into
 * @param[in]  bufsize Size of the buffer `buf` points to
 *
 * @return true if removal succeeded
 * @return false if q is NULL or empty
 */
bool queue_remove_head(queue_t *q, char *buf, size_t bufsize) {
    /* You need to fix up this code. */
    if (q == NULL || q->size == 0) {
        return false;
    }

    list_ele_t *cur = q->head;
    q->head = q->head->next;
    if (q->head == NULL) {
        q->tail = NULL;
    }
    q->size--;

    if (buf != NULL) {
        size_t length = strlen(cur->value) >= (bufsize-1) ? (bufsize-1) : strlen(cur->value);
        strncpy(buf, cur->value, length);
        buf[length] = '\0';
    }
    cur->next = NULL;
    free(cur->value);
    free(cur);
    return true;
}

/**
 * @brief Returns the number of elements in a queue
 *
 * This function runs in O(1) time.
 *
 * @param[in] q The queue to examine
 *
 * @return the number of elements in the queue, or
 *         0 if q is NULL or empty
 */
size_t queue_size(queue_t *q) {
    /* You need to write the code for this function */
    /* Remember: It should operate in O(1) time */
    if (q == NULL) {
        return 0;
    }
    return q->size;
}

/**
 * @brief Reverse the elements in a queue
 *
 * This function does not allocate or free any list elements, i.e. it does
 * not call malloc or free, including inside helper functions. Instead, it
 * rearranges the existing elements of the queue.
 *
 * @param[in] q The queue to reverse
 */
void queue_reverse(queue_t *q) {
    /* You need to write the code for this function */
    if (q == NULL || q->size == 0) {
        return;
    }
    list_ele_t *pre = NULL;
    list_ele_t *cur = q->head;
    q->head = q->tail;
    q->tail = cur;
    while (cur != NULL) {
        list_ele_t *next = cur->next;
        cur->next = pre;
        pre = cur;
        cur = next;
    }
}
