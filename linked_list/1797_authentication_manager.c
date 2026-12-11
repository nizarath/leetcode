/* 
 * authentication tokens with expiration
 *
 * only renew is O(N), but given 2000 constraint
 * this solution is better than hash table
 *
 * eviction is lazy, there is no global timer.
 * eviction is still amortized to O(1), since work to remove tokens in the first call
 * after expiration will be compensated by many calls without it
 */
struct node {
	char *id;
	int expire;     /* time (generate) + ttl */
	struct node *prev, *next;
};

typedef struct {
	int ttl;
	int cnt;		/* for CountTokens O(1) */
	struct node head;       /* dummy head */
} AuthenticationManager;

AuthenticationManager *authenticationManagerCreate(int ttl)
{
	AuthenticationManager *obj = malloc(sizeof(*obj));
	obj->ttl = ttl;
	obj->cnt = 0;
	obj->head.prev = &obj->head;
	obj->head.next = &obj->head;
	return obj;
}

/* called at each API call for lazy eviction of expired token:
 * it is enough to stop on first unexpired, since tokens are added in tail,
 * and list behaves like LRU in added-time sense
 */
static void evict(AuthenticationManager *obj, int time)
{
	struct node *p, *next;
	for (p = obj->head.next; p != &obj->head && p->expire <= time; p = next) {
		next = p->next;
		p->prev->next = p->next;
		p->next->prev = p->prev;
		free(p->id);
		free(p);
		obj->cnt--;
	}
}

void authenticationManagerGenerate(AuthenticationManager *obj, char *id, int time)
{
	evict(obj, time);
	struct node *p = malloc(sizeof(*p));
	p->id = strdup(id);
	p->expire = time + obj->ttl;
	/* append to tail */
	p->prev = obj->head.prev;
	p->next = &obj->head;
	obj->head.prev->next = p;
	obj->head.prev = p;
	obj->cnt++;
}

void authenticationManagerRenew(AuthenticationManager *obj, char *id, int time)
{
	evict(obj, time);
	for (struct node *p = obj->head.next; p != &obj->head; p = p->next)
		if (!strcmp(p->id, id)) {
			p->expire = time + obj->ttl;
			/* remove from cur pos */
			p->prev->next = p->next;
			p->next->prev = p->prev;
			/* append to tail */
			p->prev = obj->head.prev;
			p->next = &obj->head;
			obj->head.prev->next = p;
			obj->head.prev = p;
			return;
		}
}

int authenticationManagerCountUnexpiredTokens(AuthenticationManager *obj, int time)
{
	evict(obj, time);
	return obj->cnt;	/* AFTER eviction */
}

void authenticationManagerFree(AuthenticationManager *obj)
{
	struct node *p, *next;
	for (p = obj->head.next; p != &obj->head; p = next) {
		next = p->next;
		free(p->id);
		free(p);
	}
	free(obj);
}
