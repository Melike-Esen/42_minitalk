/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   server.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: meesen <meesen@student.42kocaeli.com.tr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/01 14:36:50 by meesen            #+#    #+#             */
/*   Updated: 2025/11/08 05:21:31 by meesen           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <signal.h>
#include <unistd.h>

static void	print_pid(pid_t pid)
{
	char	buffer[20];
	int		i;
	long	n;

	n = pid;
	i = 0;
	if (n == 0)
		buffer[i++] = '0';
	if (n < 0)
	{
		write(1, "-", 1);
		n = -n;
	}
	while (n > 0)
	{
		buffer[i++] = '0' + (n % 10);
		n /= 10;
	}
	while (i > 0)
	{
		i--;
		write(1, &buffer[i], 1);
	}
}

void	left_signal_handler(int signum, siginfo_t *info, void *context)
{
	static unsigned char	c = 0;
	static int				bit = 0;

	(void)context;
	if (signum == SIGUSR2)
		c |= (1 << (7 - bit));
	bit++;
	if (bit == 8)
	{
		if (c != '\0')
			write(1, &c, 1);
		bit = 0;
		c = 0;
	}
	if (info && info->si_pid > 0)
		kill(info->si_pid, SIGUSR1);
}

int	main(void)
{
	struct sigaction	mt;

	write(1, "Server PID: ", 12);
	print_pid(getpid());
	write(1, "\n", 1);
	mt.sa_sigaction = &left_signal_handler;
	sigemptyset(&mt.sa_mask);
	mt.sa_flags = SA_SIGINFO;
	sigaction(SIGUSR1, &mt, NULL);
	sigaction(SIGUSR2, &mt, NULL);
	while (1)
		pause();
	return (1);
}
