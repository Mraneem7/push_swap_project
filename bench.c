/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bench.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mrayamma <mrayamma@student.42abudhabi.a    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/26 21:00:00 by mrayamma          #+#    #+#             */
/*   Updated: 2026/11/26 21:00:00 by mrayamma         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	ft_count_op(t_bench *bench, t_op op)
{
	if (bench)
		bench->counts[op]++;
}

static int	ft_total_ops(t_bench *bench)
{
	int	total;
	int	i;

	total = 0;
	i = 0;
	while (i < OP_COUNT)
	{
		total += bench->counts[i];
		i++;
	}
	return (total);
}

static void	ft_print_disorder(t_bench *bench)
{
	long	hundredths;

	hundredths = 0;
	if (bench->max_pairs > 0)
		hundredths = (bench->inversions * 20000 + bench->max_pairs)
			/ (2 * bench->max_pairs);
	ft_putstr_fd("[bench] disorder: ", 2);
	ft_putnbr_fd((int)(hundredths / 100), 2);
	ft_putchar_fd('.', 2);
	ft_putchar_fd('0' + (hundredths % 100) / 10, 2);
	ft_putchar_fd('0' + hundredths % 10, 2);
	ft_putstr_fd("%\n", 2);
}

static void	ft_print_strategy(t_bench *bench)
{
	ft_putstr_fd("[bench] strategy: ", 2);
	if (bench->selected == STRAT_ADAPTIVE)
	{
		ft_putstr_fd("Adaptive -> ", 2);
		ft_putstr_fd(ft_strategy_name(bench->used), 2);
	}
	else
		ft_putstr_fd(ft_strategy_name(bench->selected), 2);
	ft_putstr_fd(" / ", 2);
	ft_putstr_fd(ft_strategy_class(bench->used), 2);
	ft_putchar_fd('\n', 2);
}

void	ft_print_bench(t_bench *bench)
{
	int	i;

	ft_print_disorder(bench);
	ft_print_strategy(bench);
	ft_putstr_fd("[bench] total_ops: ", 2);
	ft_putnbr_fd(ft_total_ops(bench), 2);
	ft_putstr_fd("\n[bench]", 2);
	i = 0;
	while (i < OP_COUNT)
	{
		if (i == OP_RA)
			ft_putstr_fd("\n[bench]", 2);
		ft_putchar_fd(' ', 2);
		ft_putstr_fd(ft_op_name(i), 2);
		ft_putstr_fd(": ", 2);
		ft_putnbr_fd(bench->counts[i], 2);
		i++;
	}
	ft_putchar_fd('\n', 2);
}
