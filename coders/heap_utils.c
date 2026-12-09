/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heap_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nkerstin <nkerstin@student.42heilbronn.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/11 10:04:47 by nkerstin          #+#    #+#             */
/*   Updated: 2026/12/09 16:27:10 by nkerstin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	heap_init(t_heap *heap, int cap)
{
	heap->size = 0;
	heap->cap = cap;
	if (cap)
		heap->data = malloc(cap * sizeof(*heap->data));
	else
		heap->data = NULL;
	return (cap != 0 && heap->data == NULL);
}

int	heap_less(t_request *a, t_request *b)
{
	if (a->key != b->key)
		return (a->key < b->key);
	if (a->coder_id % 2 != b->coder_id % 2)
		return (a->coder_id % 2);
	return (a->coder_id < b->coder_id);
}

void	heap_swap(t_request *a, t_request *b)
{
	t_request	tmp;

	tmp = *a;
	*a = *b;
	*b = tmp;
}

void	heap_free(t_heap *heap)
{
	free(heap->data);
	heap->data = NULL;
}
