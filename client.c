/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   client.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: meesen <meesen@student.42kocaeli.com.tr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/01 16:13:17 by meesen            #+#    #+#             */
/*   Updated: 2025/11/08 05:00:32 by meesen           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>
#include <signal.h>
#include <unistd.h>

static volatile sig_atomic_t	g_ack_received = 0;

static void	ack_handler(int signum)
{
	(void)signum;
	g_ack_received = 1;
}

static void	send_right_signal(pid_t pid, int bit)
{
	int	sig;

	sig = SIGUSR1;
	if (bit)
		sig = SIGUSR2;
	if (kill(pid, sig) == -1)
	{
		write(2, "Sinyal gonderilemedi\n", 21);
		exit(1);
	}
}

void	send_bit(pid_t pid, char c)
{
	int	bit;

	bit = 7;
	while (bit >= 0)
	{
		g_ack_received = 0;
		send_right_signal(pid, (c >> bit) & 1);
		while (!g_ack_received)
			pause();
		bit--;
	}
}

int	main(int ac, char **av)
{
	pid_t				pid;
	int					i;
	struct sigaction	sa_ack;

	if (ac != 3)
	{
		write(1, "Kullanim: ./client <PID> <mesaj>\n", 33);
		return (1);
	}
	pid = (pid_t)atoi(av[1]);
	if (pid <= 0 || kill(pid, 0) == -1)
	{
		write(2, "Hata: PID gecerli degil veya erisilemiyor\n", 42);
		return (1);
	}
	sa_ack.sa_handler = ack_handler;
	sigemptyset(&sa_ack.sa_mask);
	sa_ack.sa_flags = 0;
	sigaction(SIGUSR1, &sa_ack, NULL);
	i = 0;
	while (av[2][i])
		send_bit(pid, av[2][i++]);
	send_bit(pid, '\n');
	send_bit(pid, '\0');
	return (0);
}
