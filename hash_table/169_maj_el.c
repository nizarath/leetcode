int majorityElement(int *nums, int n)
{
        int maj;
        int count = 0;
        for (int i = 0; i < n; i++)
                if (count == 0) {
                        maj = nums[i];
                        count = 1;
                } else if (nums[i] == maj) {
                        count++;
                } else {
                        count--;
                }  
        return maj;
}

