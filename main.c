/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vkeinane <vkeinane@student.hive.fi>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2019/11/13 10:03:15 by vkeinane          #+#    #+#             */
/*   Updated: 2025/09/21 16:37:49 by vkeinane         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <fcntl.h>
#include "get_next_line.h"

// Small console program for basic file modification.
// No stdio used :)
// There is a lot that I would like to do with this small program and library if I had the energy
// First thing would be to make sure no symlinks could be used (lstat) or checking if we are 
// trying to open directory or a file. Could even block absolute paths for malicious users :D
// I would also like to make memory allocator or rather append rather than ft_strjoin that the
// get next line uses. But this app surely demonstrates some experience already.

//command enum
typedef enum e_cmd
{
	CMD_NONE,
	CMD_HELP,
	CMD_PRINT,
	CMD_APPEND,
	CMD_REPLACE,
	CMD_CLEAR
} cmd_e;

//File access error type
typedef enum e_err
{
	ERR_NONE,
	ERR_ARG_CMD_MISMATCH,
	ERR_NO_RACCESS,
	ERR_NO_WACCESS
} err_e;

//file operation struct
typedef struct t_fo
{
	int		fd1;
	int		fd2;
	cmd_e	cmd;
}fo_t;

void printCommands()
{
	//for for loop
    char *cmds[] = {
        "Commands:",
        "-p <file>             Print contents of a file",
        "-r <src> <dest>       Replace contents of <dest> with <src>",
        "-a <src> <dest>       Append contents of <src> to <dest>",
        "-c <file>             Clear contents of a file",
        "-h                    Show this help message"
    };
	
	// Not used to for loops but here is one scenario that its maybe acceptable.
	// We know the line amount so lets use that to print lines.
    for (int i = 0; i < 6; i++)
        ft_putendl(cmds[i]);
}

void printFile(int fd)
{
	char*	line;
	int		res;
	while ((res = get_next_line(fd, &line)) > 0)
	{
	    ft_putendl(line);
	    ft_strdel(&line);
	}
	if (res == -1)
    	ft_putendl("Error reading file");
}

void copyLines(int srcfd, int dstfd)
{
	char	*line;
	while (get_next_line(srcfd, &line))
	{
		ft_putendl_fd(line, dstfd);
		ft_strdel(&line);
	}
}

cmd_e get_cmd(char *arg)
{
	cmd_e	cmd;

	if (!ft_strcmp(arg,"-h"))
	{
		cmd = CMD_HELP;
	}
	else if(!ft_strcmp(arg, "-p"))
	{
		cmd = CMD_PRINT;
	}
	else if (!ft_strcmp(arg, "-a"))
	{
		cmd = CMD_APPEND;
	}
	else if (!ft_strcmp(arg, "-c"))
	{
		cmd = CMD_CLEAR;
	}
	else if (!ft_strcmp(arg, "-r"))
	{
		cmd = CMD_REPLACE;
	}
	else
	{
		cmd = CMD_NONE;
	}
	
	return cmd;
}

// Function could use some fine tuning to get more fitting errors but good enough for now
err_e validate_args(int argc, char **argv, cmd_e cmd)
{
	if ((argc == 2) && (cmd == CMD_HELP))
	{
		//say all is well, we dont need any file and access checking
		return ERR_NONE;
	}
	else if ((argc == 3) && (cmd == CMD_PRINT))
	{
		// check file exist and check access rights for print (read)
		// Symbolic links could probably f**k this and other accessess and opens as well.
		// For this demonstration it'll be fine.
		if (!access(argv[2], R_OK))
		{
			return ERR_NONE;
		}
		else
		{
			return ERR_NO_RACCESS;
		}
	}
	else if ((argc == 3) && (cmd == CMD_CLEAR))
	{
		//check file exist and check access rights for write
		if (!access(argv[2], W_OK))
		{
			return ERR_NONE;
		}
		else
		{
			return ERR_NO_WACCESS;
		}
	}
	else if ((argc == 4) && ((cmd == CMD_APPEND) || (cmd == CMD_REPLACE)))
	{
		// We need read access for first file and write
		if (!access(argv[2], R_OK))
		{
			//Ok go to next one
		}
		else
		{
			return ERR_NO_RACCESS;
		}
		
		if (!access(argv[3],W_OK))
		{
			return ERR_NONE;
		}
		else
		{
			return ERR_NO_WACCESS;
		}
	}
	else
	{
		return ERR_ARG_CMD_MISMATCH;
	}
}

void do_operation(fo_t fo)
{
	switch (fo.cmd)
	{
	case CMD_HELP:
		printCommands();
		break;
	case CMD_PRINT:
		printFile(fo.fd1);
		break;
	case CMD_REPLACE:
		// Open called with trunc only needs to add lines.
		copyLines(fo.fd1, fo.fd2);
		break;
	case CMD_CLEAR:
		//Open called with trunc so no need to do anything.
		break;
	case CMD_APPEND:
		//Open called with append so the file pointer is already at the end. Just write there.
		copyLines(fo.fd1, fo.fd2);
		break;
	default:
		// If it goes there, then some energy particle has hit the computer
		// in a way that changed this variable and just go on then.
		break;
	}
}

int main(int argc, char **argv)
{
	int		fd1;
	int		fd2;
	cmd_e	cmd;
	err_e	err;
	fo_t	fo;

	if (argc > 1)
	{
		cmd = get_cmd(argv[1]);
		if (cmd == CMD_NONE)
		{
			ft_putendl("Invalid arguments. Use -h for help");
			return 0;
		}
	}
	else
	{
		ft_putendl("Invalid arguments. Use -h for help");
		return 0;
	}

	err = validate_args(argc, argv, cmd);
	fo.cmd = cmd;

	// Print error msg if error.
	switch (err)
	{
	case ERR_NONE:
		//Do the actual file operation. but later
		break;
	case ERR_NO_RACCESS:
		ft_putendl("Input file has no read rights, or is invalid address");
		break;
	case ERR_NO_WACCESS:
		ft_putendl("Input file has no write rights, or is invalid address");
		break;
	case ERR_ARG_CMD_MISMATCH:
		// Could maybe get the cmd and display it in the plase of "this" but too lazy
		ft_putendl("Too many or too few arguments for this operation");
		break;
	default:
		break;
	}

	// If no error open needed files with correct arguments and do operation
	// Also this is quite good sized chunk of text. Should move it to another
	// function like open files or smth but this is small program and I'm lazy
	if (err == ERR_NONE)
	{
		if (cmd == CMD_APPEND)
		{
			fd1 = open(argv[2], O_RDONLY);
			if (fd1 < 0)
			{
				ft_putendl("Opening <src> file failed");
				return 0;
			}
			fd2 = open(argv[3], O_RDWR | O_APPEND);
			if (fd2 < 0)
			{
				close(fd1);
				ft_putendl("Opening <dst> file failed");
				return 0;
			}
				fo.fd1 = fd1;
				fo.fd2 = fd2;
				do_operation(fo);
				close(fd1);
				close(fd2);
		}
		if (cmd == CMD_REPLACE)
		{
			fd1 = open(argv[2], O_RDONLY);
			if (fd1 < 0)
			{
				ft_putendl("Opening <src> file failed");
				return 0;
			}
			// Truncate the file so its already empty
			fd2 = open(argv[3], O_WRONLY | O_TRUNC);
			if (fd2 < 0)
			{
				close(fd1);
				ft_putendl("Opening <dst> file failed");
				return 0;
			}
				fo.fd1 = fd1;
				fo.fd2 = fd2;
				do_operation(fo);
				close(fd1);
				close(fd2);
		}
		if (cmd == CMD_CLEAR)
		{
			fd1 = open(argv[2], O_WRONLY | O_TRUNC);
			if (fd1 < 0)
			{
				ft_putendl("Opening <file> failed");
				return 0;
			}
			close(fd1);
		}
		if (cmd == CMD_PRINT)
		{
			fd1 = open(argv[2], O_RDONLY);
			if (fd1 < 0)
			{
				ft_putendl("Opening <file> failed");
				return 0;
			}
			fo.fd1 = fd1;
			do_operation(fo);
			close(fd1);
		}
		if (cmd == CMD_HELP)
		{
			printCommands();
		}
	}
	//Just for future security this easy trick the doctors hate.
	fo.fd1 = -1;
	fo.fd2 = -1;
	return (0);
}