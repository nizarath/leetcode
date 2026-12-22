/* movement forward/backward in history is structurally identical to editor
 * task, however here we cannot insert in the middle, so there is no need in two stacks,
 * it is enough to have one array with current and last pointers -- allowing O(1) movements
 */
typedef struct {
	char **pages;
	int cur;
	int last;
	int npages;
} BrowserHistory;

BrowserHistory *browserHistoryCreate(char *homepage)
{
	BrowserHistory *hist = malloc(sizeof(*hist));
	hist->npages = 16;
	hist->pages = malloc(hist->npages * sizeof(char *));
	hist->pages[0] = strdup(homepage);
	hist->cur = 0;
	hist->last = 0;
	return hist;
}

/* cleans up all forward history */
void browserHistoryVisit(BrowserHistory *hist, char *url)
{
	if (++hist->cur == hist->npages) {
		hist->npages *= 2;
		hist->pages = realloc(hist->pages, hist->npages * sizeof(char *));
	}
	for (int i = hist->cur; i <= hist->last; i++)
		free(hist->pages[i]);
	hist->last = hist->cur;
	hist->pages[hist->cur] = strdup(url);
}

char *browserHistoryBack(BrowserHistory *hist, int steps)
{
	hist->cur = (hist->cur - steps > 0) ? hist->cur - steps : 0;
	return hist->pages[hist->cur];
}

char *browserHistoryForward(BrowserHistory *hist, int steps)
{
	hist->cur = (hist->cur + steps < hist->last) ? hist->cur + steps : hist->last;
	return hist->pages[hist->cur];
}

void browserHistoryFree(BrowserHistory *hist)
{
	for (int i = 0; i <= hist->last; i++)
		free(hist->pages[i]);
	free(hist->pages);
	free(hist);
}
