/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   server.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ysng <marvin@42.fr>                        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/03/04 10:57:40 by ysng              #+#    #+#             */
/*   Updated: 2024/03/05 15:45:24 by ysng             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minitalk.h"

void	signal_handler(int signal)
{
	static int	i;
	static int	bit;

	if (signal == SIGUSR1)
		i |= (0x01 << bit);
	bit++;
	if (bit == 8)
	{
		if (i == '\n')
		{
			i = 0;
			bit = 0;
			ft_printf("\n");
		}
		else
		{
			ft_printf("%c", i);
			i = 0;
			bit = 0;
		}
	}
}

int	main(int argc, char **argv)
{
	(void)argv;
	if (argc > 1)
	{
		ft_printf("Error: Wrong Format\n");
		ft_printf("Enter './server'\n");
		return (0);
	}
	ft_welcome();
	ft_printf("Server id 😊: %d\n", getpid());
	ft_printf("waiting for a message...\n");
	while (1)
	{
		signal(SIGUSR1, signal_handler);
		signal(SIGUSR2, signal_handler);
		pause();
	}
	return (0);
}
