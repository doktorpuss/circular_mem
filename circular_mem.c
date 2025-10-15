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

#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "circular_mem.h"

/**
 * @brief Create a new circular node.
 *
 * This function allocates a new node of type `circular_node` and initializes its value field
 * with the given data (if provided). If `data` is NULL, the value field is initialized with zeros.
 *
 * @param data   Pointer to the initial data (can be NULL).
 * @param size   Size of the data in bytes.
 * @param index  Index of the node (useful for debugging or reference).
 * @return Pointer to the newly created node, or NULL if allocation fails.
 */
circular_node *new_circular_node(void *data, int size, int index)
{
    circular_node *node = malloc(sizeof(circular_node));
    if (!node) return NULL;

    node->value = malloc(size);
    if (!node->value) {
        free(node);
        return NULL;
    }

    node->type_size = size;

    if (data != NULL)
        memcpy(node->value, data, size);
    else
        memset(node->value, 0, size);

    node->index = index;
    node->next = NULL;
    return node;
}

/**
 * @brief Create a circular linked list of nodes.
 *
 * Allocates a circular linked list with the specified number of elements. 
 * Each node will contain a copy of `default_data` (if provided).
 *
 * @param default_data Pointer to the default value copied into each node (can be NULL).
 * @param type_size    Size of each data element in bytes.
 * @param num_elements Number of nodes to create in the circular list.
 * @return Pointer to the head node of the circular list, or NULL on failure.
 */
circular_node *new_circular_mem(void *default_data, int type_size, int num_elements)
{
    if (num_elements <= 0 || type_size <= 0)
        return NULL;

    circular_node *head = new_circular_node(default_data, type_size, 0);
    if (!head) return NULL;

    circular_node *pointer = head;

    for (int i = 1; i < num_elements; i++)
    {
        circular_node *node = new_circular_node(default_data, type_size, i);
        if (!node) {
            // Free all previously created nodes if allocation fails
            circular_node *tmp = head;
            for (int j = 0; j < i; j++) {
                circular_node *next = tmp->next;
                free(tmp->value);
                free(tmp);
                tmp = next;
            }
            return NULL;
        }
        pointer->next = node;
        pointer = node;
    }

    pointer->next = head; // Connect the last node back to the head to form a ring
    return head;
}

/**
 * @brief Move the given node pointer to the next node in the circular list.
 *
 * This function updates the current node pointer to point to the next node in the list.
 *
 * @param current Address of the current node pointer.
 * @return CIRCULAR_OK if successful, or CIRCULAR_NULL_PTR if the pointer is invalid.
 */
circular_status_t circular_step(circular_node **current)
{
    if (current == NULL || *current == NULL)
        return CIRCULAR_NULL_PTR;
    *current = (*current)->next;
    return CIRCULAR_OK;
}

/**
 * @brief Push a new value into the circular memory and move to the next node.
 *
 * This function moves the current node pointer one step forward in the circular list
 * and copies the given data into the node's value buffer.
 *
 * @param current Address of the current node pointer (will be updated).
 * @param value   Pointer to the data to be stored.
 * @param size    Size of the data in bytes.
 * @return Status code (CIRCULAR_OK, CIRCULAR_NULL_PTR, CIRCULAR_MEM_ERROR, or CIRCULAR_SIZE_MISMATCH).
 */
circular_status_t circular_push_value(circular_node **current, void *value, int size)
{
    // Step to the next node
    *current = (*current)->next;

    if (current == NULL || *current == NULL)
        return CIRCULAR_NULL_PTR;

    circular_node *node = *current;

    if (node->value == NULL)
        return CIRCULAR_MEM_ERROR;

    if (size != node->type_size)  
        return CIRCULAR_SIZE_MISMATCH;

    memcpy(node->value, value, size);

    return CIRCULAR_OK;
}

/**
 * @brief Free all nodes in the circular memory.
 *
 * This function iterates through the circular list and frees both 
 * the node memory and the associated data stored within each node.
 *
 * @param head       Pointer to the head node of the circular list.
 * @param num_nodes  Number of nodes in the circular list.
 */
void free_circular_mem(circular_node *head, int num_nodes)
{
    if (!head) return;

    circular_node *ptr = head;
    for (int i = 0; i < num_nodes; i++) {
        circular_node *next = ptr->next;
        free(ptr->value);
        free(ptr);
        ptr = next;
    }
}
