/* --------------- add polynomials --------------- */
/**
 * Definition for polynomial singly-linked list.
 * struct PolyNode {
 *     int coefficient, power;
 *     PolyNode *next;
 *     PolyNode(): coefficient(0), power(0), next(nullptr) {};
 *     PolyNode(int x, int y): coefficient(x), power(y), next(nullptr) {};
 *     PolyNode(int x, int y, PolyNode* next): coefficient(x), power(y), next(next) {};
 * };
 */
class Solution {
public:
PolyNode *addPoly(PolyNode *poly1, PolyNode *poly2)
{
	PolyNode *sum = NULL, **p = &sum;
	while (poly1 && poly2) {
		int pow1 = poly1->power, pow2 = poly2->power;
		if (pow1 == pow2) {
			int coeff = poly1->coefficient + poly2->coefficient;
			if (coeff != 0) {
				*p = new PolyNode(coeff, pow1);
				p = &(*p)->next;
			}
			poly1 = poly1->next;
			poly2 = poly2->next;
		} else if (pow1 > pow2) {
			*p = new PolyNode(poly1->coefficient, pow1);
			p = &(*p)->next;
			poly1 = poly1->next;
		} else {
			*p = new PolyNode(poly2->coefficient, pow2);
			p = &(*p)->next;
			poly2 = poly2->next;
		}
	}
	for (; poly1; poly1 = poly1->next) {
		*p = new PolyNode(poly1->coefficient, poly1->power);
		p = &(*p)->next;
	}
	for (; poly2; poly2 = poly2->next) {
		*p = new PolyNode(poly2->coefficient, poly2->power);
		p = &(*p)->next;
	}
	*p = NULL;
	return sum;
}
};
