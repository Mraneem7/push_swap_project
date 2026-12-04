/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_controller.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mnageeb <mnageeb@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/21 12:23:28 by mrayamma          #+#    #+#             */
/*   Updated: 2026/12/04 15:12:15 by mnageeb          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	ft_is_sorted(t_stack *a)
{
	t_node	*cur;

	if (!a || a->size < 2)
		return (1);
	cur = a->top;
	while (cur->next)
	{
		if (cur->index > cur->next->index)
			return (0);
		cur = cur->next;
	}
	return (1);
}

double	ft_compute_disorder(t_stack *a, t_bench *bench)
{
	t_node	*i;
	t_node	*j;
	long	inv;

	inv = 0;
	i = a->top;
	while (i)
	{
		j = i->next;
		while (j)
		{
			if (i->index > j->index)
				inv++;
			j = j->next;
		}
		i = i->next;
	}
	bench->inversions = inv;
	bench->max_pairs = (long) a->size * (a->size - 1) / 2;
	if (bench->max_pairs == 0)
		return (0.0);
	return ((double) inv / (double) bench->max_pairs);
}

static t_strategy	ft_adaptive_choice(t_stack *a, double disorder)
{
	if (a->size <= 10)
		return (STRAT_SIMPLE);
	if (disorder < 0.2 && a->size <= 100)
		return (STRAT_SIMPLE);
	if (disorder < 0.5)
		return (STRAT_MEDIUM);
	return (STRAT_COMPLEX);
}

void	ft_sort_controller(t_stack *a, t_stack *b, t_bench *bench)
{
	double	disorder;

	disorder = ft_compute_disorder(a, bench);
	bench->used = bench->selected;
	if (bench->selected == STRAT_ADAPTIVE)
		bench->used = ft_adaptive_choice(a, disorder);
	if (ft_is_sorted(a))
		return ;
	if (bench->used == STRAT_SIMPLE)
		ft_sort_simple(a, b);
	else if (bench->used == STRAT_MEDIUM)
		ft_sort_medium(a, b);
	else
		ft_sort_complex(a, b);
}
