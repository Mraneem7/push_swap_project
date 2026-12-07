/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   push_swap.c                                       :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By: mrayamma <mrayamma@student.42abudhabi.ae> #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/11/21 12:30:39 by mrayamma         #+#    #+#              */
/*   Updated: 2026/12/06 18:06:29 by mrayamma        ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	ft_set_flag(char *argv, t_bench *bench, int *has_mode)
{
	t_strategy	mode;

	if (ft_strncmp(argv, "--bench", 8) == 0)
	{
		bench->enabled = 1;
		return (1);
	}
	if (ft_strncmp(argv, "--count-only", 13) == 0)
	{
		bench->count_only = 1;
		return (1);
	}
	if (ft_strncmp(argv, "--simple", 9) == 0)
		mode = STRAT_SIMPLE;
	else if (ft_strncmp(argv, "--medium", 9) == 0)
		mode = STRAT_MEDIUM;
	else if (ft_strncmp(argv, "--complex", 10) == 0)
		mode = STRAT_COMPLEX;
	else if (ft_strncmp(argv, "--adaptive", 11) == 0)
		mode = STRAT_ADAPTIVE;
	else
		return (0);
	if (*has_mode && bench->selected != mode)
		return (0);
	bench->selected = mode;
	*has_mode = 1;
	return (1);
}

static int	ft_parse_flags(int *argc, char **argv, t_bench *bench)
{
	int	i;
	int	j;
	int	has_mode;

	has_mode = 0;
	i = 1;
	j = 1;
	while (i < *argc)
	{
		if (argv[i][0] == '-' && argv[i][1] == '-')
		{
			if (!ft_set_flag(argv[i], bench, &has_mode))
				return (0);
		}
		else
		{
			argv[j] = argv[i];
			j++;
		}
		i++;
	}
	*argc = j;
	return (1);
}

static int	ft_init_and_run(int *arr, int n, t_bench *bench)
{
	t_stack	a;
	t_stack	b;

	b.top = NULL;
	b.size = 0;
	b.bench = bench;
	if (!ft_init_stack_a(&a, arr, n))
	{
		free(arr);
		return (0);
	}
	free(arr);
	a.bench = bench;
	ft_assign_index(&a);
	ft_sort_controller(&a, &b, bench);
	if (bench->count_only)
	{
		ft_putnbr_fd(bench->total_moves, 1);
		ft_putchar_fd('\n', 1);
	}
	if (bench->enabled)
		ft_print_bench(bench);
	ft_free_stack(&a);
	ft_free_stack(&b);
	return (1);
}

int	main(int argc, char **argv)
{
	t_bench	bench;
	int		*arr;
	int		n;

	ft_bzero(&bench, sizeof(t_bench));
	if (!ft_parse_flags(&argc, argv, &bench))
		return (write(2, "Error\n", 6), 1);
	if (argc < 2)
		return (0);
	arr = ft_parse_args(argc, argv, &n);
	if (!arr)
		return (write(2, "Error\n", 6), 1);
	if (!ft_init_and_run(arr, n, &bench))
		return (write(2, "Error\n", 6), 1);
	return (0);
}
