/* //////////////////////////////////////////////////////////////////////////////////////
 * includes
 */
#include "../demo.h"

/* //////////////////////////////////////////////////////////////////////////////////////
 * test
 */

// read json, write it again and compare the result
static tb_bool_t tb_demo_object_json_test(tb_char_t const* json, tb_char_t const* expected)
{
    tb_char_t data[256] = {0};
    tb_object_ref_t object = tb_object_read_from_data((tb_byte_t const*)json, tb_strlen(json));
    if (object)
    {
        tb_object_writ_to_data(object, (tb_byte_t*)data, sizeof(data) - 1, TB_OBJECT_FORMAT_JSON | TB_OBJECT_FORMAT_DEFLATE);
        tb_object_exit(object);
    }

    // trace
    tb_bool_t ok = !tb_strcmp(data, expected);
    tb_printf("%s: %s => %s\n", ok? "ok" : "failed", json, data);
    return ok;
}

// write a long string, read it again and compare the result
static tb_bool_t tb_demo_object_json_test_long(tb_char_t ch, tb_size_t size)
{
    tb_bool_t       ok = tb_false;
    tb_char_t*      cstr = tb_malloc_cstr(size + 1);
    tb_object_ref_t data = tb_null;
    tb_object_ref_t object = tb_null;
    tb_object_ref_t string = tb_null;
    do
    {
        // make string
        tb_assert_and_check_break(cstr);
        tb_memset(cstr, ch, size);
        cstr[size] = '\0';
        string = tb_oc_string_init_from_cstr(cstr);
        tb_assert_and_check_break(string);

        // write it and read it again
        data = tb_object_data(string, TB_OBJECT_FORMAT_JSON | TB_OBJECT_FORMAT_DEFLATE);
        tb_assert_and_check_break(data);
        object = tb_object_read_from_data((tb_byte_t const*)tb_oc_data_getp(data), tb_oc_data_size(data));
        tb_check_break(object && tb_object_type(object) == TB_OBJECT_TYPE_STRING);
        ok = tb_oc_string_size(object) == size && !tb_strcmp(tb_oc_string_cstr(object), cstr);

    } while (0);

    // trace
    tb_printf("%s: %lu * %c\n", ok? "ok" : "failed", size, ch);

    // exit it
    if (object) tb_object_exit(object);
    if (data) tb_object_exit(data);
    if (string) tb_object_exit(string);
    if (cstr) tb_free(cstr);
    return ok;
}

/* //////////////////////////////////////////////////////////////////////////////////////
 * main
 */
tb_int_t tb_demo_object_json_main(tb_int_t argc, tb_char_t** argv)
{
    // the other quote may be used in strings and keys
    tb_assert_and_check_return_val(tb_demo_object_json_test("[\"Don't stop\", 'say \"hi\"']", "[\"Don't stop\",\"say \\\"hi\\\"\"]"), -1);
    tb_assert_and_check_return_val(tb_demo_object_json_test("{\"it's\": 1}", "{\"it's\":1}"), -1);

    // the spaces, commas, braces and escaped characters in keys
    tb_assert_and_check_return_val(tb_demo_object_json_test("{\"first name\": 1}", "{\"first name\":1}"), -1);
    tb_assert_and_check_return_val(tb_demo_object_json_test("{\"/users/{id},{name}\": {\"a\": 1}}", "{\"/users/{id},{name}\":{\"a\":1}}"), -1);
    tb_assert_and_check_return_val(tb_demo_object_json_test("{\"C:\\\\a \\\"b\\\"\": 1}", "{\"C:\\\\a \\\"b\\\"\":1}"), -1);
    tb_assert_and_check_return_val(tb_demo_object_json_test("{\"\": 1}", "{\"\":1}"), -1);

    // the long strings
    tb_assert_and_check_return_val(tb_demo_object_json_test_long('x', 20000), -1);
    tb_assert_and_check_return_val(tb_demo_object_json_test_long('"', 20000), -1);

    // the negative numbers which need one more bit than their absolute value
    tb_assert_and_check_return_val(tb_demo_object_json_test("[-1, -127, -128, -180, -255, -256]", "[-1,-127,-128,-180,-255,-256]"), -1);
    tb_assert_and_check_return_val(tb_demo_object_json_test("[-32768, -36000, -65535, -65536]", "[-32768,-36000,-65535,-65536]"), -1);
    tb_assert_and_check_return_val(tb_demo_object_json_test("[-2147483648, -3000000000, -4294967296]", "[-2147483648,-3000000000,-4294967296]"), -1);
    tb_check_return_val(argc > 2, 0);

    // convert file
    tb_object_ref_t object = tb_object_read_from_url(argv[1]);
    if (object)
    {
        tb_object_writ_to_url(object, argv[2], TB_OBJECT_FORMAT_JSON);
        tb_object_exit(object);
    }
    return 0;
}

