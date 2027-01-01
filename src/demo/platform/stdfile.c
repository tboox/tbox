/* //////////////////////////////////////////////////////////////////////////////////////
 * includes
 */
#include "../demo.h"

/* //////////////////////////////////////////////////////////////////////////////////////
 * implementation
 */
static tb_void_t tb_test_write()
{
    tb_trace_i("=================== test stdfile writ ===================");
    tb_stdfile_write(tb_stdfile_output(), (tb_byte_t const*)"hello world!\n", tb_strlen("hello world!\n"));
}
static tb_void_t tb_test_read()
{
    tb_trace_i("=================== test stdfile read ===================");
    tb_byte_t data[4096] = {0};
    if (tb_stdfile_read(tb_stdfile_input(), data, 3))
        tb_trace_i("%s", data);
    tb_trace_i("------");

    // ignore left characters
    tb_char_t ch;
    while (tb_stdfile_getc(tb_stdfile_input(), &ch) && ch != '\n') ;
}
static tb_void_t tb_test_puts()
{
    tb_trace_i("=================== test stdfile puts ===================");
    tb_stdfile_puts(tb_stdfile_output(), "hello world!\n");
}
static tb_void_t tb_test_gets()
{
    tb_trace_i("=================== test stdfile gets ===================");
    tb_char_t data[4096] = {0};
    if (tb_stdfile_gets(tb_stdfile_input(), data, sizeof(data)))
        tb_trace_i("%s", data);
    tb_trace_i("------");
}
static tb_void_t tb_test_putc()
{
    tb_trace_i("=================== test stdfile putc ===================");
    tb_char_t const* s = "hello world!\n";
    tb_size_t        n = tb_strlen("hello world!\n");
    tb_size_t        i = 0;
    for (i = 0; i < n; i++)
        tb_stdfile_putc(tb_stdfile_output(), s[i]);
}
static tb_void_t tb_test_getc()
{
    tb_trace_i("=================== test stdfile getc ===================");
    tb_char_t ch;
    tb_int_t  i = 0;
    tb_char_t s[4096] = {0};
    while (tb_stdfile_getc(tb_stdfile_input(), &ch) && ch != '\n')
        s[i++] = (tb_char_t)ch;
    s[i] = '\0';
    tb_trace_i("%s", s);
    tb_trace_i("------");
}
static tb_void_t tb_test_peek()
{
    tb_trace_i("=================== test stdfile peek ===================");
    tb_char_t ch;
    tb_int_t  i = 0;
    tb_char_t s[4096] = {0};
    while (tb_stdfile_getc(tb_stdfile_input(), &ch) && ch != '\n')
    {
        tb_char_t ch2;
        if (tb_stdfile_peek(tb_stdfile_input(), &ch2))
            tb_trace_i("peek: %c", ch2);
        s[i++] = (tb_char_t)ch;
    }
    s[i] = '\0';
    tb_trace_i("%s", s);
    tb_trace_i("------");
}

// read all lines from stdin and compare them with the file
static tb_bool_t tb_test_lines(tb_char_t const* path)
{
    // read file
    tb_char_t       expected[256] = {0};
    tb_file_ref_t   file = tb_file_init(path, TB_FILE_MODE_RO);
    tb_assert_and_check_return_val(file, tb_false);
    tb_file_read(file, (tb_byte_t*)expected, sizeof(expected) - 1);
    tb_file_exit(file);

    // read lines
    tb_char_t line[16];
    tb_char_t data[256] = {0};
    while (tb_stdfile_gets(tb_stdfile_input(), line, sizeof(line)) && tb_strlen(data) + tb_strlen(line) < sizeof(data))
        tb_strcat(data, line);
    return !tb_strcmp(data, expected);
}

// run this demo again with a file as stdin, it must read all lines and stop at the end of file
static tb_bool_t tb_test_eof(tb_char_t const* program, tb_char_t const* content)
{
    // make the stdin file
    tb_char_t tmpdir[TB_PATH_MAXN];
    tb_char_t path[TB_PATH_MAXN];
    tb_assert_and_check_return_val(tb_directory_temporary(tmpdir, sizeof(tmpdir)), tb_false);
    tb_snprintf(path, sizeof(path), "%s%ctest_stdfile.txt", tmpdir, TB_PATH_SEPARATOR);
    tb_file_ref_t file = tb_file_init(path, TB_FILE_MODE_RW | TB_FILE_MODE_CREAT | TB_FILE_MODE_TRUNC);
    tb_assert_and_check_return_val(file, tb_false);
    tb_file_write(file, (tb_byte_t const*)content, tb_strlen(content));
    tb_file_exit(file);

    // init process
    tb_long_t status = -1;
    tb_process_attr_t attr = {0};
    attr.in.path = path;
    attr.intype = TB_PROCESS_REDIRECT_TYPE_FILEPATH;
    tb_char_t const* argv[] = {program, "platform_stdfile", path, tb_null};
    tb_process_ref_t process = tb_process_init(program, argv, &attr);
    if (process)
    {
        // wait process, kill it if it does not stop
        if (tb_process_wait(process, &status, 10000) <= 0)
        {
            tb_process_kill(process);
            tb_process_wait(process, tb_null, -1);
        }
        tb_process_exit(process);
    }
    tb_file_remove(path);

    // trace
    tb_trace_i("eof: %lu bytes: %s", tb_strlen(content), !status? "ok" : "failed");
    return !status;
}

/* //////////////////////////////////////////////////////////////////////////////////////
 * main
 */
tb_int_t tb_demo_platform_stdfile_main(tb_int_t argc, tb_char_t** argv)
{
    // run by tb_test_eof
    if (argc > 1) return tb_test_lines(argv[1])? 0 : -1;

    // test the end of stdin, the last line may have no newline
    tb_assert_and_check_return_val(tb_test_eof(argv[-1], ""), -1);
    tb_assert_and_check_return_val(tb_test_eof(argv[-1], "a\nb\n"), -1);
    tb_assert_and_check_return_val(tb_test_eof(argv[-1], "a\nb"), -1);

    tb_test_write();
    tb_test_putc();
    tb_test_puts();
    tb_test_read();
    tb_test_getc();
    tb_test_gets();
    tb_test_peek();
    return 0;
}
