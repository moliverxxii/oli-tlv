#include <stdio.h>
#include <stdint.h>
#include <string.h>

#define PRINT_BUFFER_SIZE 202
#define TO_STR(A) #A
#define PRINT_LENGTH TO_STR(102)

static int sucstatus = 0;
static int test_positive = 0;
static int test_total = 0;

static char print_buffer[PRINT_BUFFER_SIZE] = {0};

static const uint8_t DEMO_DATA[] =
{
    0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x0f,
    0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0x1a, 0x1b, 0x1c, 0x1d, 0x1e, 0x1f,
    0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x27, 0x28, 0x29, 0x2a, 0x2b, 0x2c, 0x2d, 0x2e, 0x2f,
    0x30, 0x31, 0x32, 0x33, 0x34, 0x35, 0x36, 0x37, 0x38, 0x39, 0x3a, 0x3b, 0x3c, 0x3d, 0x3e, 0x3f,
    0x40, 0x41, 0x42, 0x43, 0x44, 0x45, 0x46, 0x47, 0x48, 0x49, 0x4a, 0x4b, 0x4c, 0x4d, 0x4e, 0x4f,
    0x50, 0x51, 0x52, 0x53, 0x54, 0x55, 0x56, 0x57, 0x58, 0x59, 0x5a, 0x5b, 0x5c, 0x5d, 0x5e, 0x5f,
    0x60, 0x61, 0x62, 0x63, 0x64, 0x65, 0x66, 0x67, 0x68, 0x69, 0x6a, 0x6b, 0x6c, 0x6d, 0x6e, 0x6f,
    0x70, 0x71, 0x72, 0x73, 0x74, 0x75, 0x76, 0x77, 0x78, 0x79, 0x7a, 0x7b, 0x7c, 0x7d, 0x7e, 0x7f,
    0x80, 0x81, 0x82, 0x83, 0x84, 0x85, 0x86, 0x87, 0x88, 0x89, 0x8a, 0x8b, 0x8c, 0x8d, 0x8e, 0x8f,
    0x90, 0x91, 0x92, 0x93, 0x94, 0x95, 0x96, 0x97, 0x98, 0x99, 0x9a, 0x9b, 0x9c, 0x9d, 0x9e, 0x9f,
    0xa0, 0xa1, 0xa2, 0xa3, 0xa4, 0xa5, 0xa6, 0xa7, 0xa8, 0xa9, 0xaa, 0xab, 0xac, 0xad, 0xae, 0xaf,
    0xb0, 0xb1, 0xb2, 0xb3, 0xb4, 0xb5, 0xb6, 0xb7, 0xb8, 0xb9, 0xba, 0xbb, 0xbc, 0xbd, 0xbe, 0xbf,
    0xc0, 0xc1, 0xc2, 0xc3, 0xc4, 0xc5, 0xc6, 0xc7, 0xc8, 0xc9, 0xca, 0xcb, 0xcc, 0xcd, 0xce, 0xcf,
    0xd0, 0xd1, 0xd2, 0xd3, 0xd4, 0xd5, 0xd6, 0xd7, 0xd8, 0xd9, 0xda, 0xdb, 0xdc, 0xdd, 0xde, 0xdf,
    0xe0, 0xe1, 0xe2, 0xe3, 0xe4, 0xe5, 0xe6, 0xe7, 0xe8, 0xe9, 0xea, 0xeb, 0xec, 0xed, 0xee, 0xef,
    0xf0, 0xf1, 0xf2, 0xf3, 0xf4, 0xf5, 0xf6, 0xf7, 0xf8, 0xf9, 0xfa, 0xfb, 0xfc, 0xfd, 0xfe, 0xff
};


void print_array(const void * array_p, uint16_t length)
{
    int offset = 0;
    const uint8_t* bytes_p = array_p;
    for(uint16_t index = 0; index < length && offset < PRINT_BUFFER_SIZE; ++index)
    {
        offset += sprintf(&print_buffer[offset], "%s%02x", 0 == index ? "" : " ", bytes_p[index]);
    }
    printf("%." PRINT_LENGTH "s\n", length > 0 ? print_buffer :  "empty");
}

int compare_array(const void* a, uint16_t length_a, const void* b, uint16_t length_b)
{
    print_array(a, length_a);
    print_array(b, length_b);
    int equal = length_a == length_b;
    if(length_a == length_b)
    {
        equal = 0 == memcmp(a, b, length_a);
    }
    return equal;
}

//test space
#define PRINT_TEST(TEXT, CONDITION) do\
{\
    printf("%40s: %7s, %10s:%d\n", TEXT, (CONDITION)  ? "SUCCESS" : "FAIL", __FILE__, __LINE__);\
    test_positive += (CONDITION) != 0;\
    ++test_total;\
    sucstatus |= (CONDITION) == 0;\
} while(0)

#define TEST_INT(A, B) do\
{\
    PRINT_TEST(#A " == " #B, (A) == (B));\
} while(0)

#define TEST_ARRAY(A, LA, B, LB) do\
{\
  int condition = compare_array(A, LA, B, LB);\
  PRINT_TEST("(" #A ") == (" #B ")", condition);\
} while(0)

void TEST_PRINT_RESULT()
{
    printf("TEST RESULT: %s! (completion: %d/%d, %d%%)\n", sucstatus == 0 ? "SUCCESS" : "FAILURE", test_positive, test_total, (100*test_positive)/test_total);
}

typedef struct tlv tlv;

struct tlv
{
    union
    {
        const void* value_p;
        tlv*        child_p;
    };
    tlv*       sibling_p;
    uint16_t   length;
    uint8_t    tag;
};


//public functions
void tlv_init(tlv* this_p, uint8_t tag, uint16_t length, const void* value);
void tlv_add_child(tlv* this_p, tlv* child_p, uint8_t tag, uint16_t length, const void* value);
void tlv_insert_sibling(tlv* this_p, tlv* sibling_p, uint8_t tag, uint16_t length, const void* value);
int tlv_commit(const tlv* this_p, uint8_t* buffer, uint16_t buffer_size, uint16_t* written_length_p);
uint8_t tlv_length_of_length(uint16_t length);

int main(int argc, char* argv[])
{
    printf("bonjour\n");
    TEST_INT(tlv_length_of_length(0x7f), 1);
    TEST_INT(tlv_length_of_length(0x80), 2);
    TEST_INT(tlv_length_of_length(0x100), 3);

    tlv tlv_a;

    uint8_t out_buffer[1000] = {0};
    uint16_t out_length = 0;
    tlv_init(&tlv_a, 0x70, 0x10, DEMO_DATA);
    tlv_commit(&tlv_a, out_buffer, sizeof(out_buffer), &out_length);
    const uint8_t RESULT_A[] = {0x70, 0x10, 0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x0f};
    TEST_ARRAY(out_buffer, out_length, RESULT_A, sizeof(RESULT_A));

    tlv_init(&tlv_a, 0x70, sizeof(DEMO_DATA), DEMO_DATA);
    tlv_commit(&tlv_a, out_buffer, sizeof(out_buffer), &out_length);
    uint8_t RESULT_B[4 + sizeof(DEMO_DATA)] = {0x70, 0x82, 0x01, 0x00};
    memcpy(&RESULT_B[4], DEMO_DATA, sizeof(DEMO_DATA));
    TEST_ARRAY(out_buffer, out_length, RESULT_B, sizeof(RESULT_B));

    uint8_t RESULT_C[0x81] = {0x70, 0x7f};
    memcpy(&RESULT_C[2], DEMO_DATA, 0x7f);
    tlv_init(&tlv_a, 0x70, 0x7f, DEMO_DATA);
    tlv_commit(&tlv_a, out_buffer, sizeof(out_buffer), &out_length);
    TEST_ARRAY(out_buffer, out_length, RESULT_C, sizeof(RESULT_C));

    tlv tlv_b;
    tlv_init(&tlv_b, 0x71, 0, NULL);
    tlv_commit(&tlv_b, out_buffer, sizeof(out_buffer), &out_length);
    const uint8_t RESULT_D[] = {0x71, 0x00};
    TEST_ARRAY(out_buffer, out_length, RESULT_D, sizeof(RESULT_D));

    tlv_add_child(&tlv_b, &tlv_a, 0x72, 0, NULL);
    tlv tlv_c;
    tlv_add_child(&tlv_a, &tlv_c, 0x70, 0x2, DEMO_DATA);
    tlv tlv_d;
    tlv_insert_sibling(&tlv_c, &tlv_d, 0x73, 0x7d, DEMO_DATA);
    tlv_commit(&tlv_b, out_buffer, sizeof(out_buffer), &out_length);
    const uint8_t RESULT_E[] = {0x71, 0x00};
    TEST_ARRAY(out_buffer, out_length, RESULT_E, sizeof(RESULT_E));
    TEST_PRINT_RESULT();
    return sucstatus;
}

//private declarations
static uint8_t* tlv_length_put(uint16_t length, uint8_t* buffer_p);
static uint16_t tlv_size(const tlv* this_p);

//public definitions
void
tlv_init(tlv* this_p, uint8_t tag, uint16_t length, const void* value)
{
    this_p->value_p = value;
    this_p->length = length;
    this_p->tag = tag;
    this_p->sibling_p = NULL;
}

void tlv_add_child(tlv* this_p, tlv* child_p, uint8_t tag, uint16_t length, const void* value)
{
    tlv** successor = &this_p->child_p;
    while(*successor != NULL)
    {
        successor = &(*successor)->sibling_p;
    }
    *successor = child_p;
    tlv_init(child_p, tag, length, value);
}

void tlv_insert_sibling(tlv* this_p, tlv* sibling_p, uint8_t tag, uint16_t length, const void* value)
{
    tlv_init(sibling_p, tag, length, value);
    sibling_p->sibling_p = this_p->sibling_p;
    this_p->sibling_p = sibling_p;
}


int
tlv_commit(const tlv* this_p, uint8_t* buffer_p, uint16_t buffer_size, uint16_t* written_length_p)
{
    if(this_p->length == 0)
    {
        *written_length_p = 0;
        buffer_p[(*written_length_p)++] = this_p->tag;
        const tlv* child_p = this_p->child_p;
        uint16_t length = 0;
        while(child_p != NULL)
        {
            length += tlv_size(child_p);
            child_p = child_p->sibling_p;
        }

        uint8_t* data_p = tlv_length_put(length, &buffer_p[*written_length_p]);
        *written_length_p += tlv_length_of_length(length);

        child_p = this_p->child_p;
        while(child_p != NULL)
        {
            uint16_t child_size;
            tlv_commit(child_p, data_p, buffer_size - (data_p - buffer_p), &child_size);
            *written_length_p += child_size;
            data_p += child_size;
            child_p = child_p->sibling_p;
        }
    }
    else
    {
        buffer_p[0] = this_p->tag;
        uint8_t* data_p = tlv_length_put(this_p->length, &buffer_p[1]);
        memcpy(data_p, this_p->value_p, this_p->length);
        *written_length_p = (data_p - buffer_p) + this_p->length;
    }
    return 0;
}

uint8_t
tlv_length_of_length(uint16_t length)
{
    if(length < 0x80)
    {
        return 1;
    }
    else if(length < 0x100)
    {
        return 2;
    }
    else
    {
        return 3;
    }
}

//private definitions
static uint8_t*
tlv_length_put(uint16_t length, uint8_t* buffer_p)
{
    uint8_t lol = tlv_length_of_length(length);
    switch(lol)
    {
    case 3:
        buffer_p[0] = 0x80 | lol - 1;
        buffer_p[1] = length >> 8;
        buffer_p[2] = length & 0xFF;
        break;
    case 2:
        buffer_p[0] = 0x80 | lol - 1;
        buffer_p[1] = length & 0xFF;
        break;
    case 1:
        buffer_p[0] = length;
        break;
    default:
        break;
    }
    return buffer_p + lol;
}

static uint16_t tlv_size(const tlv* this_p)
{
    uint16_t size = 0;
    if(this_p->length == 0)
    {
        const tlv* child_p = this_p->child_p;
        while(child_p != NULL)
        {
            size += tlv_size(child_p);
            child_p = child_p->sibling_p;
        }
        size += sizeof(this_p->tag) + tlv_length_of_length(size);
    }
    else
    {
        size = sizeof(this_p->tag) + tlv_length_of_length(this_p->length) + this_p->length;
    }
    return size;
}
