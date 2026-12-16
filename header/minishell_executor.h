/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell_executor.h                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jjorda <jjorda@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/04 15:09:38 by alearroy          #+#    #+#             */
/*   Updated: 2025/08/09 10:59:59 by jjorda           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_EXECUTOR_H
# define MINISHELL_EXECUTOR_H

# include <string.h>

int		run_builtin(char **args, t_env *env);
char	**ft_envdup(char **envp);
int		find_env_var(char **env, const char *key);
int		update_env_var(char ***env, const char *key, const char *value);
int		update_env_var(char ***env, const char *key, const char *value);
int		builtin_echo(char **args);
int		builtin_cd(char **args, t_env *env);
int		builtin_cd_direct(char **args, char ***env);
int		builtin_pwd(void);
int		builtin_env(char **env);
int		builtin_unset(char **args, char ***env);
int		builtin_exit(char **args, t_env *env);
int		builtin_export(char **args, char ***env);

char	*ft_env_get(t_env *env, const char *key);
int		add_new_var(char ***env, char *new);
int		ft_is_identifier(const char *s, size_t len);

#endif
