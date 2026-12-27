/* left maintains state as well */
bool validUtf8(int *arr, int n)
{
        int left = 0;
        for (int i = 0; i < n; i++) {
                int byte = arr[i] & 0xff;
                if (left == 0) {
                        if ((byte & 0x80) == 0)
                                continue;       /* ascii */
                        if ((byte & 0xe0) == 0xc0)
                                left = 1;
                        else if ((byte & 0xf0) == 0xe0)
                                left = 2;
                        else if ((byte & 0xf8) == 0xf0)
                                left = 3;
                        else
                                return false;
                } else {
                        if ((byte & 0xc0) == 0x80)
                                left--;
                        else
                                return false;
                }
        }
        return left == 0;
}

