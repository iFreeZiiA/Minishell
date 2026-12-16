/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signal_wait.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jjorda <jjorda@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 16:00:00 by jjorda            #+#    #+#             */
/*   Updated: 2026/12/16 16:00:00 by jjorda           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../header/minishell.h"

void	setup_waiting_signals(void)
{
	signal(SIGINT, SIG_IGN);
	signal(SIGQUIT, SIG_IGN);
}

static void	handle_heredoc_sigint(int sig)
{
	g_sig = sig;
}

/* Polled by readline: a Ctrl-C ends the here-document input. */
static int	ft_stop_on_sigint(void)
{
	if (g_sig == SIGINT)
		rl_done = 1;
	return (0);
}

void	setup_heredoc_signals(void)
{
	signal(SIGINT, handle_heredoc_sigint);
	rl_event_hook = ft_stop_on_sigint;
}
