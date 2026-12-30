/* */
/* Created by joe on 4/25/25. */
/* */
#include "negative_tests.h"
#include "notation_wptt.h"
#include "unity.h"

extern bool test_util_trees_equal(const note_wptt_t *tree1, const note_wptt_t *tree2);
static void test_decode_negative_test_1(void);
static void test_decode_negative_test_2(void);
static void test_decode_negative_test_3(void);
static void test_decode_negative_test_4(void);
static void test_decode_negative_test_5(void);
static void test_decode_negative_test_6(void);
static void test_decode_negative_test_7(void);
static void test_decode_negative_test_8(void);
static void test_decode_negative_test_9(void);
static void test_decode_negative_test_10(void);
static void test_decode_negative_test_11(void);
static uint8_t test_decode_negative_decode(char *string, size_t size, size_t idx);

void test_decode_negative(void)
{
    RUN_TEST(test_decode_negative_test_1);
    RUN_TEST(test_decode_negative_test_2);
    RUN_TEST(test_decode_negative_test_3);
    RUN_TEST(test_decode_negative_test_4);
    RUN_TEST(test_decode_negative_test_5);
    RUN_TEST(test_decode_negative_test_6);
    RUN_TEST(test_decode_negative_test_7);
    RUN_TEST(test_decode_negative_test_8);
    RUN_TEST(test_decode_negative_test_9);
    RUN_TEST(test_decode_negative_test_10);
    RUN_TEST(test_decode_negative_test_11);
}

/****************************** Test 1 Data ***********************************/

/*
 *
 * - An empty string.
 */
void test_decode_negative_test_1(void)
{
    uint8_t retval = -1;
    char    string[UTIL_TANG_DEFS_MAX_CROSSINGNUM] = "";
    struct note_wptt_node_t note_wptt_node[UTIL_TANG_DEFS_MAX_CROSSINGNUM] = { NULL };
    note_wptt_node_buffer_t buffer = { (note_wptt_node_t *)&note_wptt_node,
                                       UTIL_TANG_DEFS_MAX_CROSSINGNUM,
                                       0 };
    note_wptt_t             note_wptt = { NULL,
                                          &buffer,
                                          NOTE_WPTT_V4_LABEL_UNINIT };

    retval = note_wptt_decode(string, &note_wptt);
    TEST_ASSERT_EQUAL(NOTE_DEFS_DECODE_FAIL, 0x01u & retval);
}

/****************************** Test 1 Data ***********************************/

/*
 *
 * - A missing closing delimiter.
 */
void test_decode_negative_test_2(void)
{
    uint8_t retval = -1;
    char    string[UTIL_TANG_DEFS_MAX_CROSSINGNUM] = "(";
    struct note_wptt_node_t note_wptt_node[UTIL_TANG_DEFS_MAX_CROSSINGNUM] = { NULL };
    note_wptt_node_buffer_t buffer = { (note_wptt_node_t *)&note_wptt_node,
                                       UTIL_TANG_DEFS_MAX_CROSSINGNUM,
                                       0 };
    note_wptt_t             note_wptt = { NULL,
                                          &buffer,
                                          NOTE_WPTT_V4_LABEL_UNINIT };

    retval = note_wptt_decode(string, &note_wptt);
    TEST_ASSERT_EQUAL(NOTE_DEFS_DECODE_FAIL, 0x01u & retval);
}

/****************************** Test 1 Data ***********************************/

/*
 *
 * - An unexpected character is in the string.
 */
void test_decode_negative_test_3(void)
{
    uint8_t retval = -1;
    char    string[UTIL_TANG_DEFS_MAX_CROSSINGNUM] =
        "x(4 *)";
    struct note_wptt_node_t note_wptt_node[UTIL_TANG_DEFS_MAX_CROSSINGNUM] = { NULL };
    note_wptt_node_buffer_t buffer = { (note_wptt_node_t *)&note_wptt_node,
                                       UTIL_TANG_DEFS_MAX_CROSSINGNUM,
                                       0 };
    note_wptt_t             note_wptt = { NULL,
                                          &buffer,
                                          NOTE_WPTT_V4_LABEL_UNINIT };

    retval = note_wptt_decode(string, &note_wptt);
    TEST_ASSERT_EQUAL(NOTE_DEFS_DECODE_FAIL, 0x01u & retval);
}

/****************************** Test 1 Data ***********************************/

/*
 *
 * - The string has more weights than possible.
 */
void test_decode_negative_test_4(void)
{
    uint8_t retval = -1;
    char    string[UTIL_TANG_DEFS_MAX_CROSSINGNUM] = "x(4 4)";
    struct note_wptt_node_t note_wptt_node[UTIL_TANG_DEFS_MAX_CROSSINGNUM] = { NULL };
    note_wptt_node_buffer_t buffer = { (note_wptt_node_t *)&note_wptt_node,
                                       UTIL_TANG_DEFS_MAX_CROSSINGNUM,
                                       0 };
    note_wptt_t             note_wptt = { NULL,
                                          &buffer,
                                          NOTE_WPTT_V4_LABEL_UNINIT };

    retval = note_wptt_decode(string, &note_wptt);
    TEST_ASSERT_EQUAL(NOTE_DEFS_DECODE_FAIL, 0x01u & retval);
}

/**
 * \brief Decode a string with a given state of the node buffer.
 * \param string The string to decode.
 * \param size The number of nodes in the buffer.
 * \param idx The number of nodes already used.
 * \return The return code of the decoding operation.
 */
static uint8_t test_decode_negative_decode(char *string, size_t size, size_t idx)
{
    static note_wptt_node_t note_wptt_node[UTIL_TANG_DEFS_MAX_CROSSINGNUM * 2u];
    note_wptt_node_buffer_t buffer    = { note_wptt_node, size, idx };
    note_wptt_t             note_wptt = { NULL,
                                          &buffer,
                                          NOTE_WPTT_V4_LABEL_UNINIT };

    return note_wptt_decode(string, &note_wptt);
}

/****************************** Test 5 Data ***********************************/

/*
 *
 * - A stick with more weights than there are nodes in the buffer.
 */
void test_decode_negative_test_5(void)
{
    TEST_ASSERT_EQUAL(NOTE_DEFS_DECODE_FAIL | NOTE_WPTT_DECODE_OVRUNDR_ERROR,
                      test_decode_negative_decode("i[1 2]", 1, 0));
}

/****************************** Test 6 Data ***********************************/

/*
 *
 * - A stick with more weights than possible.
 */
void test_decode_negative_test_6(void)
{
    char   string[(UTIL_TANG_DEFS_MAX_CROSSINGNUM + 1) * 2 + 3] = "i[";
    size_t i;

    for (i = 0; i <= UTIL_TANG_DEFS_MAX_CROSSINGNUM; i++)
    {
        strcat(string, "1 ");
    }
    string[strlen(string) - 1] = ']';

    TEST_ASSERT_BITS_HIGH(NOTE_DEFS_DECODE_FAIL | NOTE_WPTT_DECODE_OVRUNDR_ERROR,
                          test_decode_negative_decode(string,
                                                      UTIL_TANG_DEFS_MAX_CROSSINGNUM * 2u, 0));
}

/****************************** Test 7 Data ***********************************/

/*
 *
 * - A vertex with more children than possible.
 */
void test_decode_negative_test_7(void)
{
    char   string[(UTIL_TANG_DEFS_MAX_CROSSINGNUM + 1) * 3 + 4] = "i(";
    size_t i;

    for (i = 0; i <= UTIL_TANG_DEFS_MAX_CROSSINGNUM; i++)
    {
        strcat(string, "(1)");
    }
    strcat(string, ")");

    TEST_ASSERT_EQUAL(NOTE_DEFS_DECODE_FAIL | NOTE_WPTT_DECODE_OVRUNDR_ERROR,
                      test_decode_negative_decode(string,
                                                  UTIL_TANG_DEFS_MAX_CROSSINGNUM * 2u, 0));
}

/****************************** Test 8 Data ***********************************/

/*
 *
 * - A closing delimiter without an opening one.
 */
void test_decode_negative_test_8(void)
{
    TEST_ASSERT_EQUAL(NOTE_DEFS_DECODE_FAIL | NOTE_WPTT_DECODE_BAD_STR,
                      test_decode_negative_decode("i)(1)", 4, 0));
}

/****************************** Test 9 Data ***********************************/

/*
 *
 * - A weight outside of a vertex.
 */
void test_decode_negative_test_9(void)
{
    TEST_ASSERT_EQUAL(NOTE_DEFS_DECODE_FAIL | NOTE_WPTT_DECODE_BAD_STR,
                      test_decode_negative_decode("i5(1)", 4, 0));
}

/****************************** Test 10 Data **********************************/

/*
 *
 * - A minus sign without a number.
 */
void test_decode_negative_test_10(void)
{
    TEST_ASSERT_EQUAL(NOTE_DEFS_DECODE_FAIL | NOTE_WPTT_DECODE_BAD_STR,
                      test_decode_negative_decode("i(-)", 4, 0));
}

/****************************** Test 11 Data **********************************/

/*
 *
 * - All nodes of the buffer are already in use.
 */
void test_decode_negative_test_11(void)
{
    TEST_ASSERT_EQUAL(NOTE_DEFS_DECODE_FAIL | NOTE_WPTT_DECODE_BUFFER_ERROR,
                      test_decode_negative_decode("i[0]", 1, 1));
}
