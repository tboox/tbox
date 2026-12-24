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

