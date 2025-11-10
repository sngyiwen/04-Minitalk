/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   client.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ysng <marvin@42.fr>                        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/03/04 10:30:53 by ysng              #+#    #+#             */
/*   Updated: 2024/03/12 12:19:35 by ysng             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minitalk.h"

void	send_message(pid_t server_pid, char c)
{
	int	bit;

	bit = 0;
	while (bit < 8)
	{
		if ((c & (0x01 << bit)) != 0)
			kill(server_pid, SIGUSR1);
		else
			kill(server_pid, SIGUSR2);
		usleep(1250);
		bit++;
	}
}

void	print_error(char *error_message)
{
	write(STDERR_FILENO, "error: ", 7);
	write(STDERR_FILENO, error_message, ft_strlen(error_message));
	write(STDERR_FILENO, "\n", 1);
}

int	argcheck(int argc, char **argv)
{
	int	i;

	i = 0;
	if (argc != 3)
	{
		print_error("the number of arguments is invalid\n");
		print_error("try ./client <SERVER's PID> <\"YOUR MESSAGE\">\n>");
		return (1);
	}
	if (argv[2][i] == 0)
	{
		print_error("message cannot be empty");
		return (1);
	}
	while (argv[1][i] != '\0')
	{
		if (ft_isdigit(argv[1][i]) == 0)
		{
			print_error("invalid PID");
			return (1);
		}
		i++;
	}
	return (0);
}

int	main(int argc, char **argv)
{
	pid_t	server_pid;
	char	*message;
	int		check_argc_result;

	message = argv[2];
	check_argc_result = argcheck(argc, argv);
	if (argc == 3 && check_argc_result != 1)
	{
		server_pid = ft_atoi(argv[1]);
		ft_printf("client's PID: %d\n", getpid());
		while (*message)
		{
			send_message(server_pid, *message);
			message++;
		}
		send_message(server_pid, '\n');
	}
	return (0);
}
