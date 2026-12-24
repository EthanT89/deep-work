#include "./geometry.h"

int is_back_face(struct Triangle *t){
    float area = signed_area(t->v_screen[0], t->v_screen[1], t->v_screen[2]);

    return area > 0 ? 1 : 0;
}

float signed_area(struct Vector3 A, struct Vector3 B, struct Vector3 C ){
    /*
     * Triangle vertices:
     *
     *          C
     *        / |
     *       /  |   
     *      A___B  
     * 
     * Cross product of two vectors:
     *  | A.x A.y |
     *  | B.x B.y |
     * 
     *  Area = A.x * B.y - A.y * B.x
     * 
     *  Therefore, in the above signed_area function,
     *  A.x = B.x - A.x
     *  A.y = C.x - A.x
     *  B.x = C.y - A.y
     *  B.y = B.y - A.y
     * 
     *  Meaning that A was subtracted from both B and C to create two vectors, both originating from A, towards B and C, respectively.
     * 
     *         C
     *        ^ 
     *       /     
     *      A->B
     * 
     *  As such ^^^  
     */

    // So, 
    return (B.x - A.x) * (C.y - A.y) - (C.x - A.x) * (B.y - A.y);
}

struct EdgeSteps edge_steps(struct Vector3 v0, struct Vector3 v1, struct Vector3 v2){
    /*
     signed_area is linear in p, so each weight is just A*p.x + B*p.y + C. stepping p.x by 1 adds A:

     weight0 = signed_area(p, v1, v2) = (v1.x - p.x)(v2.y - p.y) - (v2.x - p.x)(v1.y - p.y)  -> A = v1.y - v2.y
     weight1 = signed_area(v0, p, v2) = (p.x - v0.x)(v2.y - v0.y) - (v2.x - v0.x)(p.y - v0.y)  -> A = v2.y - v0.y
     weight2 = signed_area(v0, v1, p) = (v1.x - v0.x)(p.y - v0.y) - (p.x - v0.x)(v1.y - v0.y)  -> A = v0.y - v1.y
    */
    struct EdgeSteps e;
    e.w0_dx = v1.y - v2.y;
    e.w1_dx = v2.y - v0.y;
    e.w2_dx = v0.y - v1.y;
    return e;
}

struct Vector3 get_triangle_midpoint(struct Triangle *t){
    struct Vector3 sum = v3_addition(t->v_screen[0], v3_addition(t->v_screen[1], t->v_screen[2]));
    struct Vector3 midpoint = v3_scalar_mult(sum, (1.0f / 3.0f));

    return midpoint;
}