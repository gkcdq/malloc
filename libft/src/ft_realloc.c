/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_realloc.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtian <mtian@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/09 17:13:17 by mtian             #+#    #+#             */
/*   Updated: 2025/03/09 17:13:19 by mtian            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

// Copiez uniquement la taille minimale pour éviter les lectures invalides
void	*ft_realloc(void *old_ptr, size_t old_size, size_t new_size)
{
	void	*new_ptr;

	if (!old_ptr)
		return (malloc(new_size));
	if (new_size == 0)
	{
		free(old_ptr);
		return (NULL);
	}
	new_ptr = malloc(new_size);
	if (!new_ptr)
	{
		return (NULL);
	}
	if (old_size < new_size)
	{
		ft_memcpy(new_ptr, old_ptr, old_size);
	}
	else
	{
		ft_memcpy(new_ptr, old_ptr, new_size);
	}
	free(old_ptr);
	return (new_ptr);
}
