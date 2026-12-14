/* ------------------------ peeking iterator ------------------ */
/* a wrapper over leetcode's internal Iterator which always advances
 * by next(), while wrapper can both next() and peek():
 *      struct Iterator {
 *              bool (*hasNext)();
 *              int (*next)();
 *      };
 */
struct PeekingIterator {
        struct Iterator *iter;
        bool peeked;
        int peeked_val;
};

struct PeekingIterator *Constructor(struct Iterator *iter)
{
    struct PeekingIterator *piter = malloc(sizeof(*piter));
    piter->iter = iter;
    piter->peeked = false;
    return piter;
}

int peek(struct PeekingIterator *piter)
{
        if (!piter->peeked) {
                piter->peeked_val = piter->iter->next();
                piter->peeked = true;
        }
        return piter->peeked_val;
}

int next(struct PeekingIterator *piter)
{
        if (piter->peeked) {
                piter->peeked = false;
                return piter->peeked_val;
        }
        return piter->iter->next();
}

bool hasNext(struct PeekingIterator *piter)
{
        return piter->peeked || piter->iter->hasNext();
}

void peekingIteratorFree(struct PeekingIterator *piter)
{
        free(piter);
}

