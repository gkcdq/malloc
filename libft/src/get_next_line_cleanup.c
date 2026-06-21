/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_cleanup.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtian <mtian@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/22 20:29:02 by mtian             #+#    #+#             */
/*   Updated: 2024/11/02 15:40:01 by mtian            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	get_next_line_cleanup(char **stock)
{
	int	i;

	i = 0;
	while (i < GNL_OPEN_MAX)
	{
		if (stock[i] != NULL)
		{
			free(stock[i]);
			stock[i] = NULL;
		}
		++i;
	}
}
