/**
 * @file circular_mem.c
 * @brief Circular memory linked list implementation for generic data storage.
 *
 * This library provides a generic circular linked list structure for storing 
 * user-defined data types dynamically. Each node can hold a copy of arbitrary 
 * data (through void pointers) and maintains its own size information.
 *
 * Features:
 *  - Dynamically allocates circular nodes.
 *  - Push new values into the list.
 *  - Step through the circular list safely.
 *  - Free the entire circular memory.
 *
 * Typical use case:
 *  - Create a circular memory using `new_circular_mem()`.
 *  - Insert or update data with `circular_push_value()`.
 *  - Traverse nodes using `circular_step()`.
 *  - Release all memory using `free_circular_mem()`.
 * 
 * ## Usage Notes
 *  - When retrieving data from a node, **you must cast `value` to the correct type**:
 *    ```c
 *     <your_type> *data = (<your_type> *)current->value;
 *     printf("Field: %d\n", data->some_field);
 *    ```
 *  - All nodes in a circular list must store data of the same type and size.
 *  - Always call `free_circular_mem()` after usage to avoid memory leaks.
 *  - Incorrect `type_size` or wrong casting may lead to undefined behavior.
 *
 * Author: [doktorpuss]
 * Date:   [2025-10-15]
 */

#ifndef CIRCULAR_MEM_H
#define CIRCULAR_MEM_H

#include <stdint.h>
#include <stddef.h>

/**
 * @enum circular_status_t
 * @brief Represents the operation status of circular memory functions.
 */
typedef enum
{
    CIRCULAR_OK = 0,           /**< Operation completed successfully */
    CIRCULAR_NULL_PTR,         /**< Null pointer was passed as an argument */
    CIRCULAR_SIZE_MISMATCH,    /**< Data size does not match the node's stored size */
    CIRCULAR_MEM_ERROR,        /**< Memory allocation or access error */
    CIRCULAR_EMPTY,            /**< Memory structure is empty (for FIFO-like uses) */
    CIRCULAR_FULL              /**< Memory structure is full (for limited-size uses) */
} circular_status_t;

/**
 * @struct circular_node
 * @brief Represents a node in the circular memory list.
 *
 * Each node holds a dynamically allocated data block (`value`),
 * its data size (`type_size`), an index identifier (`index`),
 * and a pointer to the next node (`next`).
 */
typedef struct circular_node {
    void *value;                /**< Pointer to stored data block */
    int index;                  /**< Node index (for user-defined tracking) */
    size_t type_size;           /**< Size of the stored data type */
    struct circular_node *next; /**< Pointer to the next node (circular link) */
} circular_node;

/**
 * @brief Allocates and initializes a new node with specified data.
 *
 * @param data Pointer to the initial data (can be NULL to zero-initialize)
 * @param size Size of the data to allocate
 * @param index Index to assign to this node
 * @return Pointer to the newly created node, or NULL if allocation fails
 */
circular_node *new_circular_node(void *data, int size, int index);

/**
 * @brief Creates a circular linked list with a given number of nodes.
 *
 * @param default_data Pointer to default initialization data (can be NULL)
 * @param type_size Size of each node's data block
 * @param num_elements Number of nodes to allocate in the circular list
 * @return Pointer to the head node, or NULL on allocation failure
 */
circular_node *new_circular_mem(void *default_data, int type_size, int num_elements);

/**
 * @brief Stores a new value into the current node and moves to the next node.
 *
 * @param current Double pointer to the current node (will be updated to next)
 * @param value Pointer to the data to copy into the node
 * @param size Size of the data to copy
 * @return Operation status (`CIRCULAR_OK`, `CIRCULAR_SIZE_MISMATCH`, etc.)
 */
circular_status_t circular_push_value(circular_node **current, void *value, int size);

/**
 * @brief Frees all nodes and their stored data from a circular list.
 *
 * @param head Pointer to the head node of the list
 * @param num_nodes Total number of nodes to free
 */
void free_circular_mem(circular_node *head, int num_nodes);

#endif /* CIRCULAR_MEM_H */
