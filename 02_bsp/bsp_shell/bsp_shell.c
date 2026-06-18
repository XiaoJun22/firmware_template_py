/**
******************************************************************************
* @file    bsp_shell.c
* @author  LQ
* @brief
*
******************************************************************************
*/
/* Includes ------------------------------------------------------------------*/
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "bsp_shell_port.h"
#include "bsp_shell.h"

/* Private define ------------------------------------------------------------*/

/* ASCII control characters */
#define ASCII_NUL 0x00
#define ASCII_LF 0x0A
#define ASCII_CR 0x0D

/* private typedef  ----------------------------------------------------------*/
typedef struct
{
    shell_program_t fn; /*!< Command function to call on match */
    const char *name;   /*!< Command name to search for match */
    const char *desc;   /*!< Command description for help */
} shell_cmt_t;

/**
 * \brief           LwSHELL main structure
 */
typedef struct
{
    char buff[CONFIG_SHELL_MAX_INPUT + 1];
    uint8_t buff_ptr;
    uint8_t argc;
    char *argv[CONFIG_SHELL_MAX_COMMAND_ARGS];
    shell_cmt_t cmds[CONFIG_SHELL_MAX_COMMANDS];
    uint8_t cmds_cnt;
} shell_t;

static shell_t shell;

/* Internal macros -----------------------------------------------------------*/

/** Get array element count */
#define SHELL_ARRAYSIZE(x) (sizeof(x) / sizeof((x)[0]))

/** Append a character to the input buffer */
#define SHELL_ADD_CH(ch)                                        \
    do                                                          \
    {                                                           \
        if (shell.buff_ptr < (SHELL_ARRAYSIZE(shell.buff) - 1)) \
        {                                                       \
            shell.buff[shell.buff_ptr] = (char)(ch);            \
            shell.buff[++shell.buff_ptr] = '\0';                \
        }                                                       \
    } while (0)

/** Reset input buffer and argv pointers */
#define SHELL_RESET_BUFF()                            \
    do                                                \
    {                                                 \
        memset(shell.buff, 0x00, sizeof(shell.buff)); \
        memset(shell.argv, 0x00, sizeof(shell.argv)); \
        shell.buff_ptr = 0;                           \
    } while (0)

/* Private function prototypes -----------------------------------------------*/
static void prv_parse_input(void);

#if 0
int32_t shell_read(int32_t argc, char **argv)
{
    char buf[32] = {0};
    int32_t addr = (int32_t)atoi(argv[1]);
    int32_t value = *(int32_t *)addr;

    snprintf(buf, sizeof(buf), "R: %d, \r\n", value);
    SHELL_OUT(buf);
    (void)argc;
    return 0;
}

int32_t shell_write(int32_t argc, char **argv)
{
    char buf[32] = {0};
    int32_t addr = (int32_t)atoi(argv[1]);
    int32_t value = atoi(argv[2]);

    *(int32_t *)addr = value;

    snprintf(buf, sizeof(buf), "W: %d, \r\n", value);
    SHELL_OUT(buf);
    (void)argc;
    return 0;
}

#endif

/* Exported functions --------------------------------------------------------*/

/**
 * @brief  Initialize shell instance
 */
void bsp_shell_init(void)
{
    memset(&shell, 0x00, sizeof(shell));
    _shell_port_init();
}

/**
 * @brief  Register a new command (dynamic)
 * @return 0 on success, -1 on param error, -2 on table full
 */
int8_t bsp_shell_register(const char *cmd_name, shell_program_t cmd_fn, const char *desc)
{
    if (cmd_name == NULL || cmd_fn == NULL || strlen(cmd_name) == 0)
    {
        return -1; /* Parameter error */
    }

    if (shell.cmds_cnt < SHELL_ARRAYSIZE(shell.cmds))
    {
        shell.cmds[shell.cmds_cnt].name = cmd_name;
        shell.cmds[shell.cmds_cnt].fn = cmd_fn;
        shell.cmds[shell.cmds_cnt].desc = desc;
        shell.cmds_cnt++;
        return 0; /* Success */
    }

    return -2; /* Table full */
}

/**
 * @brief  Feed input data to shell (replaces old shell_task + shell_reader)
 */
void bsp_shell_process(const void *data, size_t len)
{
    const char *p = (const char *)data;

    if (data == NULL || len == 0)
    {
        return;
    }

    for (size_t i = 0; i < len; i++)
    {
        switch (p[i])
        {
        case ASCII_CR:
        case ASCII_LF:
            /* Echo newline */
            SHELL_OUT((p[i] == ASCII_CR) ? "\r" : "\n");
            /* Parse and execute command */
            prv_parse_input();
            /* Reset buffer for next input */
            SHELL_RESET_BUFF();
            break;

        default:
            /* Echo printable characters */
            if (p[i] >= 0x20 && p[i] < 0x7F)
            {
                /* Echo single char */
                char echo[2] = {p[i], '\0'};
                SHELL_OUT(echo);
                /* Add to buffer */
                SHELL_ADD_CH(p[i]);
            }
            break;
        }
    }
}

/* Private functions ---------------------------------------------------------*/

/**
 * @brief  Parse input buffer and execute matching command
 *
 * Parses the buffer into argc/argv, handling:
 *   - Space-delimited arguments
 *   - Double-quoted arguments (with escaped quotes)
 *   - Built-in "listcmd" command
 *   - "-h" help flag for each command
 */
static void prv_parse_input(void)
{
    size_t s_len;
    char *str;

    /* Validate: buffer must be non-empty and strlen matches buff_ptr */
    s_len = strlen(shell.buff);
    if (s_len != shell.buff_ptr || shell.buff_ptr == 0)
    {
        return;
    }

    /* Reset arg state */
    shell.argc = 0;
    shell.argv[0] = shell.buff;

    str = shell.buff;
    while (*str != '\0')
    {
        /* Skip leading spaces */
        while (*str == ' ' && ++str)
        {
        }
        if (*str == '\0')
        {
            break;
        }

        /* Check for quoted argument */
        if (*str == '\"')
        {
            ++str;
            shell.argv[shell.argc++] = str;
            while (*str != '\0')
            {
                if (*str == '\\')
                {
                    ++str;
                    if (*str == '\"')
                    {
                        ++str;
                    }
                }
                else if (*str == '\"')
                {
                    *str = '\0';
                    ++str;
                    break;
                }
                else
                {
                    ++str;
                }
            }
        }
        else
        {
            /* Non-quoted argument: delimited by space */
            shell.argv[shell.argc++] = str;
            while (*str != ' ' && *str != '\0')
            {
                if (*str == '\"')
                {
                    *str = '\0'; /* stray quote -> terminate */
                }
                ++str;
            }
            if (*str == '\0')
            {
                break;
            }
            *str = '\0';
            ++str;
        }

        /* Stop if we hit max args */
        if ((size_t)shell.argc >= SHELL_ARRAYSIZE(shell.argv))
        {
            break;
        }
    }

    /* Command dispatch */
    if (shell.argc > 0)
    {
        const shell_cmt_t *ccmd = NULL;
        size_t arg_len = strlen(shell.argv[0]);

        /* Search registered commands */
        for (size_t idx = 0; idx < shell.cmds_cnt; idx++)
        {
            if (arg_len == strlen(shell.cmds[idx].name) &&
                strncmp(shell.cmds[idx].name, shell.argv[0], arg_len) == 0)
            {
                ccmd = &shell.cmds[idx];
                break;
            }
        }

        if (ccmd != NULL)
        {
            /* Execute command function */
            ccmd->fn(shell.argc, shell.argv);
        }
        /* Built-in "--help" */
        else if (strncmp(shell.argv[0], "--help", 6) == 0)
        {
            SHELL_OUT("Registered commands:\r\n");
            for (size_t idx = 0; idx < shell.cmds_cnt; idx++)
            {
                SHELL_OUT("  ");
                SHELL_OUT(shell.cmds[idx].name);
                SHELL_OUT("\t- ");
                SHELL_OUT(shell.cmds[idx].desc);
                SHELL_OUT("\r\n");
            }
        }
        /* Unknown command */
        else
        {
            SHELL_OUT("Unknown command, type \"--help\" to list commands\r\n");
        }
    }
}

/* test function -------------------------------------------------------------*/

#if 0
/* ----- test global variables (known addresses) ----- */
static int32_t g_test_read_val = 0x12345678;
static int32_t g_test_write_val = 0;

/* ----- test command functions ----- */
static int32_t test_cmd_read(int32_t argc, char **argv)
{
    (void)argc;
    (void)argv;
    char buf[32];
    snprintf(buf, sizeof(buf), "%d\r\n", g_test_read_val);
    SHELL_OUT(buf);
    return 0;
}

static int32_t test_cmd_write(int32_t argc, char **argv)
{
    (void)argc;
    (void)argv;
    g_test_write_val = 99;
    char buf[32];
    snprintf(buf, sizeof(buf), "%d\r\n", g_test_write_val);
    SHELL_OUT(buf);
    return 0;
}

static int32_t test_cmd_readback(int32_t argc, char **argv)
{
    (void)argc;
    (void)argv;
    char buf[32];
    snprintf(buf, sizeof(buf), "%d\r\n", g_test_write_val);
    SHELL_OUT(buf);
    return 0;
}
static int32_t test_cmd_hello(int32_t argc, char **argv)
{
    (void)argc;
    (void)argv;
    SHELL_OUT("Hello, Nucleo!\r\n");
    return 0;
}

static int32_t test_cmd_echo(int32_t argc, char **argv)
{
    for (int32_t i = 1; i < argc; i++)
    {
        if (i > 1)
            SHELL_OUT(" ");
        SHELL_OUT(argv[i]);
    }
    SHELL_OUT("\r\n");
    return 0;
}

static int32_t test_cmd_add(int32_t argc, char **argv)
{
    if (argc < 3)
    {
        SHELL_OUT("Usage: add <a> <b>\r\n");
        return -1;
    }
    int a = 0, b = 0;
    /* simple atoi */
    for (char *p = argv[1]; *p; p++)
        a = a * 10 + (*p - '0');
    for (char *p = argv[2]; *p; p++)
        b = b * 10 + (*p - '0');
    char buf[32];
    snprintf(buf, sizeof(buf), "%d\r\n", a + b);
    SHELL_OUT(buf);
    return 0;
}

static int32_t test_cmd_info(int32_t argc, char **argv)
{
    (void)argc;
    (void)argv;
    SHELL_OUT("bsp_shell test - PC only\r\n");
    return 0;
}

#define TEST_SEND(data) shell_input(data, strlen(data))

void _test_shell(void)
{
    SHELL_OUT("======== bsp_shell PC test ========\r\n\r\n");

    /* 1. init */
    shell_init();

    /* 2. register commands */
    SHELL_OUT("[TEST] register commands...\r\n");
    shell_register("hello", test_cmd_hello, "Print hello message");
    shell_register("echo", test_cmd_echo, "Echo back arguments");
    shell_register("add", test_cmd_add, "Add two integers: add <a> <b>");
    shell_register("info", test_cmd_info, "Show shell info");
    shell_register("t_read", test_cmd_read, "Read known global var");
    shell_register("t_write", test_cmd_write, "Write known global var");
    shell_register("t_readback", test_cmd_readback, "Read back after write");

    /* 3. execute hello */
    SHELL_OUT("\r\n[TEST] >>> hello\r\n");
    TEST_SEND("hello\r\n");

    /* 4. execute echo */
    SHELL_OUT("\r\n[TEST] >>> echo foo bar baz\r\n");
    TEST_SEND("echo foo bar baz\r\n");

    /* 5. execute add */
    SHELL_OUT("\r\n[TEST] >>> add 12 34\r\n");
    TEST_SEND("add 12 34\r\n");

    /* 6. unknown command */
    SHELL_OUT("\r\n[TEST] >>> unknown_cmd\r\n");
    TEST_SEND("unknown_cmd\r\n");

    /* 7. list all commands (--help) */
    SHELL_OUT("\r\n[TEST] >>> --help\r\n");
    TEST_SEND("--help\r\n");

    /* 8. empty input */
    SHELL_OUT("\r\n[TEST] >>> (empty line)\r\n");
    TEST_SEND("\r\n");

    /* 9. quoted argument */
    SHELL_OUT("\r\n[TEST] >>> echo \"hello world\"\r\n");
    TEST_SEND("echo \"hello world\"\r\n");

    /* 10. read known global variable */
    SHELL_OUT("\r\n[TEST] >>> t_read\r\n");
    TEST_SEND("t_read\r\n");

    /* 11. write known global variable */
    SHELL_OUT("\r\n[TEST] >>> t_write\r\n");
    TEST_SEND("t_write\r\n");

    /* 12. read back after write */
    SHELL_OUT("\r\n[TEST] >>> t_readback\r\n");
    TEST_SEND("t_readback\r\n");

    SHELL_OUT("\r\n======== test done ========\r\n");
}

int main(void)
{
    _test_shell();
    return 0;
}

#endif

/********************************* END OF FILE ********************************/
