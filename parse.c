/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: febraga- <febraga-@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/13 19:13:04 by febraga-          #+#    #+#             */
/*   Updated: 2026/05/13 19:13:06 by febraga-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

long long convert_number(char *str)
{
    long long res;
    int i;

    i = 0;
    res = 0;
    while (str[i])
    {
        if (str[i] < '0' || str[i] > '9')
            return -1;
        res = (res *10) + (str[i] - '0');
        i++;
    }
    if (res > 2147483647)
            return -1;
    return (res);
}

int check_scheduler(char *str)
{
    if (strcmp(str, "fifo") == 0)
        return (1);
    else if(strcmp(str, "edf") == 0)
        return(0);
    return (-1);
}

int init_data_args(t_data *data, char **argv, int argc)
{
    (void)argc;
    data->num_coders = convert_number(argv[1]);
    data->time_to_burnout = convert_number(argv[2]);
    data->time_to_compile = convert_number(argv[3]);
    data->time_to_debug = convert_number(argv[4]);
    data->time_to_refactor = convert_number(argv[5]);
    data->dongle_cooldown = convert_number(argv[7]);
    data->scheduler = check_scheduler(argv[8]);

    data->compiles_required = convert_number(argv[6]);

    if (data->num_coders <= 0 || data->time_to_burnout < 0 ||
        data->time_to_compile < 0 || data->time_to_debug < 0 ||
        data->time_to_refactor < 0 || data->dongle_cooldown < 0 ||
        data->scheduler == -1 || data->compiles_required < 0)
        return (0);
    return (1);
}
