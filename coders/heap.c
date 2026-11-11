/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heap.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nkerstin <nkerstin@student.42heilbronn.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/11 09:40:55 by nkerstin          #+#    #+#             */
/*   Updated: 2026/11/11 10:19:46 by nkerstin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static void	sift_down(t_heap *heap, int i)
{
	int	left;
	int	right;
	int	min;

	while (1)
	{
		left = 2 * i + 1;
		right = left + 1;
		min = i;
		if (left < heap->size && heap_less(&heap->data[left],
				&heap->data[min]))
			min = left;
		if (right < heap->size && heap_less(&heap->data[right],
				&heap->data[min]))
			min = right;
		if (min == i)
			return ;
		heap_swap(&heap->data[i], &heap->data[min]);
		i = min;
	}
}

int	heap_push(t_heap *heap, t_request req)
{
	int	i;
	int	parent;

	if (heap->size == heap->cap)
		return (1);
	i = heap->size;
	heap->data[i] = req;
	heap->size ++;
	while (i > 0)
	{
		parent = (i - 1) / 2;
		if (!heap_less(&heap->data[i], &heap->data[parent]))
			break ;
		heap_swap(&heap->data[i], &heap->data[parent]);
		i = parent;
	}
	return (0);
}

t_request	*heap_peek(t_heap *heap)
{
	if (heap->size == 0)
		return (NULL);
	return (&heap->data[0]);
}

int	heap_pop(t_heap *heap)
{
	if (heap->size == 0)
		return (1);
	heap->size--;
	heap->data[0] = heap->data[heap->size];
	sift_down(heap, 0);
	return (0);
}
