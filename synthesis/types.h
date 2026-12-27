typedef struct {
    float x;
} vec1;

typedef struct {
    float x;
    float y;
} vec2;

typedef struct {
    float x;
    float y;
    float z;
} vec3;

typedef struct {
    vec1 features;
    int class;
} sample1d;

typedef struct {
    vec2 features;
    int class;
} sample2d;

typedef struct {
    vec3 features;
    int class;
} sample3d;