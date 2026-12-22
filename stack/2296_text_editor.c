/*
 * gap buffer editor 
 */
#define MAX_LEN	 800000

/* cursor position is implicit from ltop/rtop */
typedef struct {
	char lbuf[MAX_LEN];
	char rbuf[MAX_LEN];
	int ltop;
	int rtop;
} TextEditor;

/* to ensure no page faults when malloc and hence fast runtime */
static TextEditor ed;

TextEditor *textEditorCreate(void)
{
	ed.ltop = 0;
	ed.rtop = 0;
	return &ed;
}

void textEditorAddText(TextEditor *ed, char *text)
{
	int n = strlen(text);
	memcpy(ed->lbuf + ed->ltop, text, n);
	ed->ltop += n;
}

/* returns number of deleted chars */
int textEditorDeleteText(TextEditor *ed, int k)
{
	if (k > ed->ltop)
		k = ed->ltop;
	ed->ltop -= k;
	return k;
}

/* returns min(10, left) */
char *textEditorCursorLeft(TextEditor *ed, int k)
{
	if (k > ed->ltop)
		k = ed->ltop;
	while (k--)
		ed->rbuf[ed->rtop++] = ed->lbuf[--ed->ltop];
	int nret = ed->ltop < 10 ? ed->ltop : 10;
	char *buf = malloc(nret + 1);
	memcpy(buf, ed->lbuf + ed->ltop - nret, nret);
	buf[nret] = 0;
	return buf;
}

/* returns min(10, left) */
char *textEditorCursorRight(TextEditor *ed, int k)
{
	if (k > ed->rtop)
		k = ed->rtop;
	while (k--)
		ed->lbuf[ed->ltop++] = ed->rbuf[--ed->rtop];
	int nret = ed->ltop < 10 ? ed->ltop : 10;
	char *buf = malloc(nret + 1);
	memcpy(buf, ed->lbuf + ed->ltop - nret, nret);
	buf[nret] = 0;
	return buf;
}

void textEditorFree(TextEditor *ed)
{
}
