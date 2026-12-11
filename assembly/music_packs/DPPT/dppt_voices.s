@ GENERATED voice data for the DPPT music pack (source: CyanSMP64 NDS music expansion).
@ Everything here is prefixed "dppt_" so it can never clash with other packs or vanilla data.
.include "music_voice_macros.inc"

.section .rodata


.set dppt_KeySplitTable6, . - 0    @ | 43 | 57 | 64 | 71 | 76 | 83 | 88
	.byte 0  @  0
	.byte 0  @  1
	.byte 0  @  2
	.byte 0  @  3
	.byte 0  @  4
	.byte 0  @  5
	.byte 0  @  6
	.byte 0  @  7
	.byte 0  @  8
	.byte 0  @  9
	.byte 0  @ 10
	.byte 0  @ 11
	.byte 0  @ 12
	.byte 0  @ 13
	.byte 0  @ 14
	.byte 0  @ 15
	.byte 0  @ 16
	.byte 0  @ 17
	.byte 0  @ 18
	.byte 0  @ 19
	.byte 0  @ 20
	.byte 0  @ 21
	.byte 0  @ 22
	.byte 0  @ 23
	.byte 0  @ 24
	.byte 0  @ 25
	.byte 0  @ 26
	.byte 0  @ 27
	.byte 0  @ 28
	.byte 0  @ 29
	.byte 0  @ 30
	.byte 0  @ 31
	.byte 0  @ 32
	.byte 0  @ 33
	.byte 0  @ 34
	.byte 0  @ 35
	.byte 0  @ 36
	.byte 0  @ 37
	.byte 0  @ 38
	.byte 0  @ 39
	.byte 0  @ 40
	.byte 0  @ 41
	.byte 0  @ 42
	.byte 0  @ 43
	.byte 1  @ 44
	.byte 1  @ 45
	.byte 1  @ 46
	.byte 1  @ 47
	.byte 1  @ 48
	.byte 1  @ 49
	.byte 1  @ 50
	.byte 1  @ 51
	.byte 1  @ 52
	.byte 1  @ 53
	.byte 1  @ 54
	.byte 1  @ 55
	.byte 1  @ 56
	.byte 1  @ 57
	.byte 2  @ 58
	.byte 2  @ 59
	.byte 2  @ 60
	.byte 2  @ 61
	.byte 2  @ 62
	.byte 2  @ 63
	.byte 2  @ 64
	.byte 3  @ 65
	.byte 3  @ 66
	.byte 3  @ 67
	.byte 3  @ 68
	.byte 3  @ 69
	.byte 3  @ 70
	.byte 3  @ 71
	.byte 4  @ 72
	.byte 4  @ 73
	.byte 4  @ 74
	.byte 4  @ 75
	.byte 4  @ 76
	.byte 5  @ 77
	.byte 5  @ 78
	.byte 5  @ 79
	.byte 5  @ 80
	.byte 5  @ 81
	.byte 5  @ 82
	.byte 5  @ 83
	.byte 6  @ 84
	.byte 6  @ 85
	.byte 6  @ 86
	.byte 6  @ 87
	.byte 6  @ 88
	.byte 7  @ 89
	.byte 7  @ 90
	.byte 7  @ 91
	.byte 7  @ 92
	.byte 7  @ 93
	.byte 7  @ 94
	.byte 7  @ 95
	.byte 7  @ 96
	.byte 7  @ 97
	.byte 7  @ 98
	.byte 7  @ 99
	.byte 7  @ 100
	.byte 7  @ 101
	.byte 7  @ 102
	.byte 7  @ 103
	.byte 7  @ 104
	.byte 7  @ 105
	.byte 7  @ 106
	.byte 7  @ 107
	.byte 7  @ 108
	.byte 7  @ 109
	.byte 7  @ 110
	.byte 7  @ 111
	.byte 7  @ 112
	.byte 7  @ 113
	.byte 7  @ 114
	.byte 7  @ 115
	.byte 7  @ 116
	.byte 7  @ 117
	.byte 7  @ 118
	.byte 7  @ 119
	.byte 7  @ 120
	.byte 7  @ 121
	.byte 7  @ 122
	.byte 7  @ 123
	.byte 7  @ 124
	.byte 7  @ 125
	.byte 7  @ 126
	.byte 7  @ 127

.set dppt_KeySplitTable7, . - 0    @ | 30
	.byte 0 @  0
	.byte 0 @  1
	.byte 0 @  2
	.byte 0 @  3
	.byte 0 @  4
	.byte 0 @  5
	.byte 0 @  6
	.byte 0 @  7
	.byte 0 @  8
	.byte 0 @  9
	.byte 0 @ 10
	.byte 0 @ 11
	.byte 0 @ 12
	.byte 0 @ 13
	.byte 0 @ 14
	.byte 0 @ 15
	.byte 0 @ 16
	.byte 0 @ 17
	.byte 0 @ 18
	.byte 0 @ 19
	.byte 0 @ 20
	.byte 0 @ 21
	.byte 0 @ 22
	.byte 0 @ 23
	.byte 0 @ 24
	.byte 0 @ 25
	.byte 0 @ 26
	.byte 0 @ 27
	.byte 0 @ 28
	.byte 0 @ 29
	.byte 0 @ 30
	.byte 1 @ 31
	.byte 1 @ 32
	.byte 1 @ 33
	.byte 1 @ 34
	.byte 1 @ 35
	.byte 1 @ 36
	.byte 1 @ 37
	.byte 1 @ 38
	.byte 1 @ 39
	.byte 1 @ 40
	.byte 1 @ 41
	.byte 1 @ 42
	.byte 1 @ 43
	.byte 1 @ 44
	.byte 1 @ 45
	.byte 1 @ 46
	.byte 1 @ 47
	.byte 1 @ 48
	.byte 1 @ 49
	.byte 1 @ 50
	.byte 1 @ 51
	.byte 1 @ 52
	.byte 1 @ 53
	.byte 1 @ 54
	.byte 1 @ 55
	.byte 1 @ 56
	.byte 1 @ 57
	.byte 1 @ 58
	.byte 1 @ 59
	.byte 1 @ 60
	.byte 1 @ 61
	.byte 1 @ 62
	.byte 1 @ 63
	.byte 1 @ 64
	.byte 1 @ 65
	.byte 1 @ 66
	.byte 1 @ 67
	.byte 1 @ 68
	.byte 1 @ 69
	.byte 1 @ 70
	.byte 1 @ 71
	.byte 1 @ 72
	.byte 1 @ 73
	.byte 1 @ 74
	.byte 1 @ 75
	.byte 1 @ 76
	.byte 1 @ 77
	.byte 1 @ 78
	.byte 1 @ 79
	.byte 1 @ 80
	.byte 1 @ 81
	.byte 1 @ 82
	.byte 1 @ 83
	.byte 1 @ 84
	.byte 1 @ 85
	.byte 1 @ 86
	.byte 1 @ 87
	.byte 1 @ 88
	.byte 1 @ 89
	.byte 1 @ 90
	.byte 1 @ 91
	.byte 1 @ 92
	.byte 1 @ 93
	.byte 1 @ 94
	.byte 1 @ 95
	.byte 1 @ 96
	.byte 1 @ 97
	.byte 1 @ 98
	.byte 1 @ 99
	.byte 1 @ 100
	.byte 1 @ 101
	.byte 1 @ 102
	.byte 1 @ 103
	.byte 1 @ 104
	.byte 1 @ 105
	.byte 1 @ 106
	.byte 1 @ 107
	.byte 1 @ 108
	.byte 1 @ 109
	.byte 1 @ 110
	.byte 1 @ 111
	.byte 1 @ 112
	.byte 1 @ 113
	.byte 1 @ 114
	.byte 1 @ 115
	.byte 1 @ 116
	.byte 1 @ 117
	.byte 1 @ 118
	.byte 1 @ 119
	.byte 1 @ 120
	.byte 1 @ 121
	.byte 1 @ 122
	.byte 1 @ 123
	.byte 1 @ 124
	.byte 1 @ 125
	.byte 1 @ 126
	.byte 1 @ 127

.set dppt_KeySplitTable8, . - 0    @ | 54
	.byte 0 @  0
	.byte 0 @  1
	.byte 0 @  2
	.byte 0 @  3
	.byte 0 @  4
	.byte 0 @  5
	.byte 0 @  6
	.byte 0 @  7
	.byte 0 @  8
	.byte 0 @  9
	.byte 0 @ 10
	.byte 0 @ 11
	.byte 0 @ 12
	.byte 0 @ 13
	.byte 0 @ 14
	.byte 0 @ 15
	.byte 0 @ 16
	.byte 0 @ 17
	.byte 0 @ 18
	.byte 0 @ 19
	.byte 0 @ 20
	.byte 0 @ 21
	.byte 0 @ 22
	.byte 0 @ 23
	.byte 0 @ 24
	.byte 0 @ 25
	.byte 0 @ 26
	.byte 0 @ 27
	.byte 0 @ 28
	.byte 0 @ 29
	.byte 0 @ 30
	.byte 0 @ 31
	.byte 0 @ 32
	.byte 0 @ 33
	.byte 0 @ 34
	.byte 0 @ 35
	.byte 0 @ 36
	.byte 0 @ 37
	.byte 0 @ 38
	.byte 0 @ 39
	.byte 0 @ 40
	.byte 0 @ 41
	.byte 0 @ 42
	.byte 0 @ 43
	.byte 0 @ 44
	.byte 0 @ 45
	.byte 0 @ 46
	.byte 0 @ 47
	.byte 0 @ 48
	.byte 0 @ 49
	.byte 0 @ 50
	.byte 0 @ 51
	.byte 0 @ 52
	.byte 0 @ 53
	.byte 0 @ 54
	.byte 1 @ 55
	.byte 1 @ 56
	.byte 1 @ 57
	.byte 1 @ 58
	.byte 1 @ 59
	.byte 1 @ 60
	.byte 1 @ 61
	.byte 1 @ 62
	.byte 1 @ 63
	.byte 1 @ 64
	.byte 1 @ 65
	.byte 1 @ 66
	.byte 1 @ 67
	.byte 1 @ 68
	.byte 1 @ 69
	.byte 1 @ 70
	.byte 1 @ 71
	.byte 1 @ 72
	.byte 1 @ 73
	.byte 1 @ 74
	.byte 1 @ 75
	.byte 1 @ 76
	.byte 1 @ 77
	.byte 1 @ 78
	.byte 1 @ 79
	.byte 1 @ 80
	.byte 1 @ 81
	.byte 1 @ 82
	.byte 1 @ 83
	.byte 1 @ 84
	.byte 1 @ 85
	.byte 1 @ 86
	.byte 1 @ 87
	.byte 1 @ 88
	.byte 1 @ 89
	.byte 1 @ 90
	.byte 1 @ 91
	.byte 1 @ 92
	.byte 1 @ 93
	.byte 1 @ 94
	.byte 1 @ 95
	.byte 1 @ 96
	.byte 1 @ 97
	.byte 1 @ 98
	.byte 1 @ 99
	.byte 1 @ 100
	.byte 1 @ 101
	.byte 1 @ 102
	.byte 1 @ 103
	.byte 1 @ 104
	.byte 1 @ 105
	.byte 1 @ 106
	.byte 1 @ 107
	.byte 1 @ 108
	.byte 1 @ 109
	.byte 1 @ 110
	.byte 1 @ 111
	.byte 1 @ 112
	.byte 1 @ 113
	.byte 1 @ 114
	.byte 1 @ 115
	.byte 1 @ 116
	.byte 1 @ 117
	.byte 1 @ 118
	.byte 1 @ 119
	.byte 1 @ 120
	.byte 1 @ 121
	.byte 1 @ 122
	.byte 1 @ 123
	.byte 1 @ 124
	.byte 1 @ 125
	.byte 1 @ 126
	.byte 1 @ 127

.set dppt_KeySplitTable9, . - 0    @ | 55
	.byte 0 @  0
	.byte 0 @  1
	.byte 0 @  2
	.byte 0 @  3
	.byte 0 @  4
	.byte 0 @  5
	.byte 0 @  6
	.byte 0 @  7
	.byte 0 @  8
	.byte 0 @  9
	.byte 0 @ 10
	.byte 0 @ 11
	.byte 0 @ 12
	.byte 0 @ 13
	.byte 0 @ 14
	.byte 0 @ 15
	.byte 0 @ 16
	.byte 0 @ 17
	.byte 0 @ 18
	.byte 0 @ 19
	.byte 0 @ 20
	.byte 0 @ 21
	.byte 0 @ 22
	.byte 0 @ 23
	.byte 0 @ 24
	.byte 0 @ 25
	.byte 0 @ 26
	.byte 0 @ 27
	.byte 0 @ 28
	.byte 0 @ 29
	.byte 0 @ 30
	.byte 0 @ 31
	.byte 0 @ 32
	.byte 0 @ 33
	.byte 0 @ 34
	.byte 0 @ 35
	.byte 0 @ 36
	.byte 0 @ 37
	.byte 0 @ 38
	.byte 0 @ 39
	.byte 0 @ 40
	.byte 0 @ 41
	.byte 0 @ 42
	.byte 0 @ 43
	.byte 0 @ 44
	.byte 0 @ 45
	.byte 0 @ 46
	.byte 0 @ 47
	.byte 0 @ 48
	.byte 0 @ 49
	.byte 0 @ 50
	.byte 0 @ 51
	.byte 0 @ 52
	.byte 0 @ 53
	.byte 0 @ 54
	.byte 0 @ 55
	.byte 1 @ 56
	.byte 1 @ 57
	.byte 1 @ 58
	.byte 1 @ 59
	.byte 1 @ 60
	.byte 1 @ 61
	.byte 1 @ 62
	.byte 1 @ 63
	.byte 1 @ 64
	.byte 1 @ 65
	.byte 1 @ 66
	.byte 1 @ 67
	.byte 1 @ 68
	.byte 1 @ 69
	.byte 1 @ 70
	.byte 1 @ 71
	.byte 1 @ 72
	.byte 1 @ 73
	.byte 1 @ 74
	.byte 1 @ 75
	.byte 1 @ 76
	.byte 1 @ 77
	.byte 1 @ 78
	.byte 1 @ 79
	.byte 1 @ 80
	.byte 1 @ 81
	.byte 1 @ 82
	.byte 1 @ 83
	.byte 1 @ 84
	.byte 1 @ 85
	.byte 1 @ 86
	.byte 1 @ 87
	.byte 1 @ 88
	.byte 1 @ 89
	.byte 1 @ 90
	.byte 1 @ 91
	.byte 1 @ 92
	.byte 1 @ 93
	.byte 1 @ 94
	.byte 1 @ 95
	.byte 1 @ 96
	.byte 1 @ 97
	.byte 1 @ 98
	.byte 1 @ 99
	.byte 1 @ 100
	.byte 1 @ 101
	.byte 1 @ 102
	.byte 1 @ 103
	.byte 1 @ 104
	.byte 1 @ 105
	.byte 1 @ 106
	.byte 1 @ 107
	.byte 1 @ 108
	.byte 1 @ 109
	.byte 1 @ 110
	.byte 1 @ 111
	.byte 1 @ 112
	.byte 1 @ 113
	.byte 1 @ 114
	.byte 1 @ 115
	.byte 1 @ 116
	.byte 1 @ 117
	.byte 1 @ 118
	.byte 1 @ 119
	.byte 1 @ 120
	.byte 1 @ 121
	.byte 1 @ 122
	.byte 1 @ 123
	.byte 1 @ 124
	.byte 1 @ 125
	.byte 1 @ 126
	.byte 1 @ 127

.set dppt_KeySplitTable10, . - 0    @ | 43 | 57
	.byte 0 @  0
	.byte 0 @  1
	.byte 0 @  2
	.byte 0 @  3
	.byte 0 @  4
	.byte 0 @  5
	.byte 0 @  6
	.byte 0 @  7
	.byte 0 @  8
	.byte 0 @  9
	.byte 0 @ 10
	.byte 0 @ 11
	.byte 0 @ 12
	.byte 0 @ 13
	.byte 0 @ 14
	.byte 0 @ 15
	.byte 0 @ 16
	.byte 0 @ 17
	.byte 0 @ 18
	.byte 0 @ 19
	.byte 0 @ 20
	.byte 0 @ 21
	.byte 0 @ 22
	.byte 0 @ 23
	.byte 0 @ 24
	.byte 0 @ 25
	.byte 0 @ 26
	.byte 0 @ 27
	.byte 0 @ 28
	.byte 0 @ 29
	.byte 0 @ 30
	.byte 0 @ 31
	.byte 0 @ 32
	.byte 0 @ 33
	.byte 0 @ 34
	.byte 0 @ 35
	.byte 0 @ 36
	.byte 0 @ 37
	.byte 0 @ 38
	.byte 0 @ 39
	.byte 0 @ 40
	.byte 0 @ 41
	.byte 0 @ 42
	.byte 0 @ 43
	.byte 1 @ 44
	.byte 1 @ 45
	.byte 1 @ 46
	.byte 1 @ 47
	.byte 1 @ 48
	.byte 1 @ 49
	.byte 1 @ 50
	.byte 1 @ 51
	.byte 1 @ 52
	.byte 1 @ 53
	.byte 1 @ 54
	.byte 1 @ 55
	.byte 1 @ 56
	.byte 1 @ 57
	.byte 2 @ 58
	.byte 2 @ 59
	.byte 2 @ 60
	.byte 2 @ 61
	.byte 2 @ 62
	.byte 2 @ 63
	.byte 2 @ 64
	.byte 2 @ 65
	.byte 2 @ 66
	.byte 2 @ 67
	.byte 2 @ 68
	.byte 2 @ 69
	.byte 2 @ 70
	.byte 2 @ 71
	.byte 2 @ 72
	.byte 2 @ 73
	.byte 2 @ 74
	.byte 2 @ 75
	.byte 2 @ 76
	.byte 2 @ 77
	.byte 2 @ 78
	.byte 2 @ 79
	.byte 2 @ 80
	.byte 2 @ 81
	.byte 2 @ 82
	.byte 2 @ 83
	.byte 2 @ 84
	.byte 2 @ 85
	.byte 2 @ 86
	.byte 2 @ 87
	.byte 2 @ 88
	.byte 2 @ 89
	.byte 2 @ 90
	.byte 2 @ 91
	.byte 2 @ 92
	.byte 2 @ 93
	.byte 2 @ 94
	.byte 2 @ 95
	.byte 2 @ 96
	.byte 2 @ 97
	.byte 2 @ 98
	.byte 2 @ 99
	.byte 2 @ 100
	.byte 2 @ 101
	.byte 2 @ 102
	.byte 2 @ 103
	.byte 2 @ 104
	.byte 2 @ 105
	.byte 2 @ 106
	.byte 2 @ 107
	.byte 2 @ 108
	.byte 2 @ 109
	.byte 2 @ 110
	.byte 2 @ 111
	.byte 2 @ 112
	.byte 2 @ 113
	.byte 2 @ 114
	.byte 2 @ 115
	.byte 2 @ 116
	.byte 2 @ 117
	.byte 2 @ 118
	.byte 2 @ 119
	.byte 2 @ 120
	.byte 2 @ 121
	.byte 2 @ 122
	.byte 2 @ 123
	.byte 2 @ 124
	.byte 2 @ 125
	.byte 2 @ 126
	.byte 2 @ 127

.set dppt_KeySplitTable11, . - 0    @ | 47 | 59 | 71 | 83 | 95
	.byte 0 @  0
	.byte 0 @  1
	.byte 0 @  2
	.byte 0 @  3
	.byte 0 @  4
	.byte 0 @  5
	.byte 0 @  6
	.byte 0 @  7
	.byte 0 @  8
	.byte 0 @  9
	.byte 0 @ 10
	.byte 0 @ 11
	.byte 0 @ 12
	.byte 0 @ 13
	.byte 0 @ 14
	.byte 0 @ 15
	.byte 0 @ 16
	.byte 0 @ 17
	.byte 0 @ 18
	.byte 0 @ 19
	.byte 0 @ 20
	.byte 0 @ 21
	.byte 0 @ 22
	.byte 0 @ 23
	.byte 0 @ 24
	.byte 0 @ 25
	.byte 0 @ 26
	.byte 0 @ 27
	.byte 0 @ 28
	.byte 0 @ 29
	.byte 0 @ 30
	.byte 0 @ 31
	.byte 0 @ 32
	.byte 0 @ 33
	.byte 0 @ 34
	.byte 0 @ 35
	.byte 0 @ 36
	.byte 0 @ 37
	.byte 0 @ 38
	.byte 0 @ 39
	.byte 0 @ 40
	.byte 0 @ 41
	.byte 0 @ 42
	.byte 0 @ 43
	.byte 0 @ 44
	.byte 0 @ 45
	.byte 0 @ 46
	.byte 0 @ 47
	.byte 1 @ 48
	.byte 1 @ 49
	.byte 1 @ 50
	.byte 1 @ 51
	.byte 1 @ 52
	.byte 1 @ 53
	.byte 1 @ 54
	.byte 1 @ 55
	.byte 1 @ 56
	.byte 1 @ 57
	.byte 1 @ 58
	.byte 1 @ 59
	.byte 2 @ 60
	.byte 2 @ 61
	.byte 2 @ 62
	.byte 2 @ 63
	.byte 2 @ 64
	.byte 2 @ 65
	.byte 2 @ 66
	.byte 2 @ 67
	.byte 2 @ 68
	.byte 2 @ 69
	.byte 2 @ 70
	.byte 2 @ 71
	.byte 3 @ 72
	.byte 3 @ 73
	.byte 3 @ 74
	.byte 3 @ 75
	.byte 3 @ 76
	.byte 3 @ 77
	.byte 3 @ 78
	.byte 3 @ 79
	.byte 3 @ 80
	.byte 3 @ 81
	.byte 3 @ 82
	.byte 3 @ 83
	.byte 4 @ 84
	.byte 4 @ 85
	.byte 4 @ 86
	.byte 4 @ 87
	.byte 4 @ 88
	.byte 4 @ 89
	.byte 4 @ 90
	.byte 4 @ 91
	.byte 4 @ 92
	.byte 4 @ 93
	.byte 4 @ 94
	.byte 4 @ 95
	.byte 5 @ 96
	.byte 5 @ 97
	.byte 5 @ 98
	.byte 5 @ 99
	.byte 5 @ 100
	.byte 5 @ 101
	.byte 5 @ 102
	.byte 5 @ 103
	.byte 5 @ 104
	.byte 5 @ 105
	.byte 5 @ 106
	.byte 5 @ 107
	.byte 5 @ 108
	.byte 5 @ 109
	.byte 5 @ 110
	.byte 5 @ 111
	.byte 5 @ 112
	.byte 5 @ 113
	.byte 5 @ 114
	.byte 5 @ 115
	.byte 5 @ 116
	.byte 5 @ 117
	.byte 5 @ 118
	.byte 5 @ 119
	.byte 5 @ 120
	.byte 5 @ 121
	.byte 5 @ 122
	.byte 5 @ 123
	.byte 5 @ 124
	.byte 5 @ 125
	.byte 5 @ 126
	.byte 5 @ 127

.set dppt_KeySplitTable12, . - 0    @ | 71 | 83
	.byte 0 @  0
	.byte 0 @  1
	.byte 0 @  2
	.byte 0 @  3
	.byte 0 @  4
	.byte 0 @  5
	.byte 0 @  6
	.byte 0 @  7
	.byte 0 @  8
	.byte 0 @  9
	.byte 0 @ 10
	.byte 0 @ 11
	.byte 0 @ 12
	.byte 0 @ 13
	.byte 0 @ 14
	.byte 0 @ 15
	.byte 0 @ 16
	.byte 0 @ 17
	.byte 0 @ 18
	.byte 0 @ 19
	.byte 0 @ 20
	.byte 0 @ 21
	.byte 0 @ 22
	.byte 0 @ 23
	.byte 0 @ 24
	.byte 0 @ 25
	.byte 0 @ 26
	.byte 0 @ 27
	.byte 0 @ 28
	.byte 0 @ 29
	.byte 0 @ 30
	.byte 0 @ 31
	.byte 0 @ 32
	.byte 0 @ 33
	.byte 0 @ 34
	.byte 0 @ 35
	.byte 0 @ 36
	.byte 0 @ 37
	.byte 0 @ 38
	.byte 0 @ 39
	.byte 0 @ 40
	.byte 0 @ 41
	.byte 0 @ 42
	.byte 0 @ 43
	.byte 0 @ 44
	.byte 0 @ 45
	.byte 0 @ 46
	.byte 0 @ 47
	.byte 0 @ 48
	.byte 0 @ 49
	.byte 0 @ 50
	.byte 0 @ 51
	.byte 0 @ 52
	.byte 0 @ 53
	.byte 0 @ 54
	.byte 0 @ 55
	.byte 0 @ 56
	.byte 0 @ 57
	.byte 0 @ 58
	.byte 0 @ 59
	.byte 0 @ 60
	.byte 0 @ 61
	.byte 0 @ 62
	.byte 0 @ 63
	.byte 0 @ 64
	.byte 0 @ 65
	.byte 0 @ 66
	.byte 0 @ 67
	.byte 0 @ 68
	.byte 0 @ 69
	.byte 0 @ 70
	.byte 0 @ 71
	.byte 1 @ 72
	.byte 1 @ 73
	.byte 1 @ 74
	.byte 1 @ 75
	.byte 1 @ 76
	.byte 1 @ 77
	.byte 1 @ 78
	.byte 1 @ 79
	.byte 1 @ 80
	.byte 1 @ 81
	.byte 1 @ 82
	.byte 1 @ 83
	.byte 2 @ 84
	.byte 2 @ 85
	.byte 2 @ 86
	.byte 2 @ 87
	.byte 2 @ 88
	.byte 2 @ 89
	.byte 2 @ 90
	.byte 2 @ 91
	.byte 2 @ 92
	.byte 2 @ 93
	.byte 2 @ 94
	.byte 2 @ 95
	.byte 2 @ 96
	.byte 2 @ 97
	.byte 2 @ 98
	.byte 2 @ 99
	.byte 2 @ 100
	.byte 2 @ 101
	.byte 2 @ 102
	.byte 2 @ 103
	.byte 2 @ 104
	.byte 2 @ 105
	.byte 2 @ 106
	.byte 2 @ 107
	.byte 2 @ 108
	.byte 2 @ 109
	.byte 2 @ 110
	.byte 2 @ 111
	.byte 2 @ 112
	.byte 2 @ 113
	.byte 2 @ 114
	.byte 2 @ 115
	.byte 2 @ 116
	.byte 2 @ 117
	.byte 2 @ 118
	.byte 2 @ 119
	.byte 2 @ 120
	.byte 2 @ 121
	.byte 2 @ 122
	.byte 2 @ 123
	.byte 2 @ 124
	.byte 2 @ 125
	.byte 2 @ 126
	.byte 2 @ 127

.set dppt_KeySplitTable13, . - 0    @ | 48 | 65 | 76 | 88
	.byte 0 @  0
	.byte 0 @  1
	.byte 0 @  2
	.byte 0 @  3
	.byte 0 @  4
	.byte 0 @  5
	.byte 0 @  6
	.byte 0 @  7
	.byte 0 @  8
	.byte 0 @  9
	.byte 0 @ 10
	.byte 0 @ 11
	.byte 0 @ 12
	.byte 0 @ 13
	.byte 0 @ 14
	.byte 0 @ 15
	.byte 0 @ 16
	.byte 0 @ 17
	.byte 0 @ 18
	.byte 0 @ 19
	.byte 0 @ 20
	.byte 0 @ 21
	.byte 0 @ 22
	.byte 0 @ 23
	.byte 0 @ 24
	.byte 0 @ 25
	.byte 0 @ 26
	.byte 0 @ 27
	.byte 0 @ 28
	.byte 0 @ 29
	.byte 0 @ 30
	.byte 0 @ 31
	.byte 0 @ 32
	.byte 0 @ 33
	.byte 0 @ 34
	.byte 0 @ 35
	.byte 0 @ 36
	.byte 0 @ 37
	.byte 0 @ 38
	.byte 0 @ 39
	.byte 0 @ 40
	.byte 0 @ 41
	.byte 0 @ 42
	.byte 0 @ 43
	.byte 0 @ 44
	.byte 0 @ 45
	.byte 0 @ 46
	.byte 0 @ 47
	.byte 0 @ 48
	.byte 1 @ 49
	.byte 1 @ 50
	.byte 1 @ 51
	.byte 1 @ 52
	.byte 1 @ 53
	.byte 1 @ 54
	.byte 1 @ 55
	.byte 1 @ 56
	.byte 1 @ 57
	.byte 1 @ 58
	.byte 1 @ 59
	.byte 1 @ 60
	.byte 1 @ 61
	.byte 1 @ 62
	.byte 1 @ 63
	.byte 1 @ 64
	.byte 1 @ 65
	.byte 2 @ 66
	.byte 2 @ 67
	.byte 2 @ 68
	.byte 2 @ 69
	.byte 2 @ 70
	.byte 2 @ 71
	.byte 2 @ 72
	.byte 2 @ 73
	.byte 2 @ 74
	.byte 2 @ 75
	.byte 2 @ 76
	.byte 3 @ 77
	.byte 3 @ 78
	.byte 3 @ 79
	.byte 3 @ 80
	.byte 3 @ 81
	.byte 3 @ 82
	.byte 3 @ 83
	.byte 3 @ 84
	.byte 3 @ 85
	.byte 3 @ 86
	.byte 3 @ 87
	.byte 3 @ 88
	.byte 4 @ 89
	.byte 4 @ 90
	.byte 4 @ 91
	.byte 4 @ 92
	.byte 4 @ 93
	.byte 4 @ 94
	.byte 4 @ 95
	.byte 4 @ 96
	.byte 4 @ 97
	.byte 4 @ 98
	.byte 4 @ 99
	.byte 4 @ 100
	.byte 4 @ 101
	.byte 4 @ 102
	.byte 4 @ 103
	.byte 4 @ 104
	.byte 4 @ 105
	.byte 4 @ 106
	.byte 4 @ 107
	.byte 4 @ 108
	.byte 4 @ 109
	.byte 4 @ 110
	.byte 4 @ 111
	.byte 4 @ 112
	.byte 4 @ 113
	.byte 4 @ 114
	.byte 4 @ 115
	.byte 4 @ 116
	.byte 4 @ 117
	.byte 4 @ 118
	.byte 4 @ 119
	.byte 4 @ 120
	.byte 4 @ 121
	.byte 4 @ 122
	.byte 4 @ 123
	.byte 4 @ 124
	.byte 4 @ 125
	.byte 4 @ 126
	.byte 4 @ 127

.set dppt_KeySplitTable14, . - 0    @ | 66 | 78 | 90
	.byte 0 @  0
	.byte 0 @  1
	.byte 0 @  2
	.byte 0 @  3
	.byte 0 @  4
	.byte 0 @  5
	.byte 0 @  6
	.byte 0 @  7
	.byte 0 @  8
	.byte 0 @  9
	.byte 0 @ 10
	.byte 0 @ 11
	.byte 0 @ 12
	.byte 0 @ 13
	.byte 0 @ 14
	.byte 0 @ 15
	.byte 0 @ 16
	.byte 0 @ 17
	.byte 0 @ 18
	.byte 0 @ 19
	.byte 0 @ 20
	.byte 0 @ 21
	.byte 0 @ 22
	.byte 0 @ 23
	.byte 0 @ 24
	.byte 0 @ 25
	.byte 0 @ 26
	.byte 0 @ 27
	.byte 0 @ 28
	.byte 0 @ 29
	.byte 0 @ 30
	.byte 0 @ 31
	.byte 0 @ 32
	.byte 0 @ 33
	.byte 0 @ 34
	.byte 0 @ 35
	.byte 0 @ 36
	.byte 0 @ 37
	.byte 0 @ 38
	.byte 0 @ 39
	.byte 0 @ 40
	.byte 0 @ 41
	.byte 0 @ 42
	.byte 0 @ 43
	.byte 0 @ 44
	.byte 0 @ 45
	.byte 0 @ 46
	.byte 0 @ 47
	.byte 0 @ 48
	.byte 0 @ 49
	.byte 0 @ 50
	.byte 0 @ 51
	.byte 0 @ 52
	.byte 0 @ 53
	.byte 0 @ 54
	.byte 0 @ 55
	.byte 0 @ 56
	.byte 0 @ 57
	.byte 0 @ 58
	.byte 0 @ 59
	.byte 0 @ 60
	.byte 0 @ 61
	.byte 0 @ 62
	.byte 0 @ 63
	.byte 0 @ 64
	.byte 0 @ 65
	.byte 0 @ 66
	.byte 1 @ 67
	.byte 1 @ 68
	.byte 1 @ 69
	.byte 1 @ 70
	.byte 1 @ 71
	.byte 1 @ 72
	.byte 1 @ 73
	.byte 1 @ 74
	.byte 1 @ 75
	.byte 1 @ 76
	.byte 1 @ 77
	.byte 1 @ 78
	.byte 2 @ 79
	.byte 2 @ 80
	.byte 2 @ 81
	.byte 2 @ 82
	.byte 2 @ 83
	.byte 2 @ 84
	.byte 2 @ 85
	.byte 2 @ 86
	.byte 2 @ 87
	.byte 2 @ 88
	.byte 2 @ 89
	.byte 2 @ 90
	.byte 3 @ 91
	.byte 3 @ 92
	.byte 3 @ 93
	.byte 3 @ 94
	.byte 3 @ 95
	.byte 3 @ 96
	.byte 3 @ 97
	.byte 3 @ 98
	.byte 3 @ 99
	.byte 3 @ 100
	.byte 3 @ 101
	.byte 3 @ 102
	.byte 3 @ 103
	.byte 3 @ 104
	.byte 3 @ 105
	.byte 3 @ 106
	.byte 3 @ 107
	.byte 3 @ 108
	.byte 3 @ 109
	.byte 3 @ 110
	.byte 3 @ 111
	.byte 3 @ 112
	.byte 3 @ 113
	.byte 3 @ 114
	.byte 3 @ 115
	.byte 3 @ 116
	.byte 3 @ 117
	.byte 3 @ 118
	.byte 3 @ 119
	.byte 3 @ 120
	.byte 3 @ 121
	.byte 3 @ 122
	.byte 3 @ 123
	.byte 3 @ 124
	.byte 3 @ 125
	.byte 3 @ 126
	.byte 3 @ 127

.set dppt_KeySplitTable15, . - 0    @ | 36 | 52 | 67
	.byte 0 @  0
	.byte 0 @  1
	.byte 0 @  2
	.byte 0 @  3
	.byte 0 @  4
	.byte 0 @  5
	.byte 0 @  6
	.byte 0 @  7
	.byte 0 @  8
	.byte 0 @  9
	.byte 0 @ 10
	.byte 0 @ 11
	.byte 0 @ 12
	.byte 0 @ 13
	.byte 0 @ 14
	.byte 0 @ 15
	.byte 0 @ 16
	.byte 0 @ 17
	.byte 0 @ 18
	.byte 0 @ 19
	.byte 0 @ 20
	.byte 0 @ 21
	.byte 0 @ 22
	.byte 0 @ 23
	.byte 0 @ 24
	.byte 0 @ 25
	.byte 0 @ 26
	.byte 0 @ 27
	.byte 0 @ 28
	.byte 0 @ 29
	.byte 0 @ 30
	.byte 0 @ 31
	.byte 0 @ 32
	.byte 0 @ 33
	.byte 0 @ 34
	.byte 0 @ 35
	.byte 0 @ 36
	.byte 1 @ 37
	.byte 1 @ 38
	.byte 1 @ 39
	.byte 1 @ 40
	.byte 1 @ 41
	.byte 1 @ 42
	.byte 1 @ 43
	.byte 1 @ 44
	.byte 1 @ 45
	.byte 1 @ 46
	.byte 1 @ 47
	.byte 1 @ 48
	.byte 1 @ 49
	.byte 1 @ 50
	.byte 1 @ 51
	.byte 1 @ 52
	.byte 2 @ 53
	.byte 2 @ 54
	.byte 2 @ 55
	.byte 2 @ 56
	.byte 2 @ 57
	.byte 2 @ 58
	.byte 2 @ 59
	.byte 2 @ 60
	.byte 2 @ 61
	.byte 2 @ 62
	.byte 2 @ 63
	.byte 2 @ 64
	.byte 2 @ 65
	.byte 2 @ 66
	.byte 2 @ 67
	.byte 3 @ 68
	.byte 3 @ 69
	.byte 3 @ 70
	.byte 3 @ 71
	.byte 3 @ 72
	.byte 3 @ 73
	.byte 3 @ 74
	.byte 3 @ 75
	.byte 3 @ 76
	.byte 3 @ 77
	.byte 3 @ 78
	.byte 3 @ 79
	.byte 3 @ 80
	.byte 3 @ 81
	.byte 3 @ 82
	.byte 3 @ 83
	.byte 3 @ 84
	.byte 3 @ 85
	.byte 3 @ 86
	.byte 3 @ 87
	.byte 3 @ 88
	.byte 3 @ 89
	.byte 3 @ 90
	.byte 3 @ 91
	.byte 3 @ 92
	.byte 3 @ 93
	.byte 3 @ 94
	.byte 3 @ 95
	.byte 3 @ 96
	.byte 3 @ 97
	.byte 3 @ 98
	.byte 3 @ 99
	.byte 3 @ 100
	.byte 3 @ 101
	.byte 3 @ 102
	.byte 3 @ 103
	.byte 3 @ 104
	.byte 3 @ 105
	.byte 3 @ 106
	.byte 3 @ 107
	.byte 3 @ 108
	.byte 3 @ 109
	.byte 3 @ 110
	.byte 3 @ 111
	.byte 3 @ 112
	.byte 3 @ 113
	.byte 3 @ 114
	.byte 3 @ 115
	.byte 3 @ 116
	.byte 3 @ 117
	.byte 3 @ 118
	.byte 3 @ 119
	.byte 3 @ 120
	.byte 3 @ 121
	.byte 3 @ 122
	.byte 3 @ 123
	.byte 3 @ 124
	.byte 3 @ 125
	.byte 3 @ 126
	.byte 3 @ 127

.set dppt_KeySplitTable16, . - 0    @ | 59 | 77 | 89
	.byte 0 @  0
	.byte 0 @  1
	.byte 0 @  2
	.byte 0 @  3
	.byte 0 @  4
	.byte 0 @  5
	.byte 0 @  6
	.byte 0 @  7
	.byte 0 @  8
	.byte 0 @  9
	.byte 0 @ 10
	.byte 0 @ 11
	.byte 0 @ 12
	.byte 0 @ 13
	.byte 0 @ 14
	.byte 0 @ 15
	.byte 0 @ 16
	.byte 0 @ 17
	.byte 0 @ 18
	.byte 0 @ 19
	.byte 0 @ 20
	.byte 0 @ 21
	.byte 0 @ 22
	.byte 0 @ 23
	.byte 0 @ 24
	.byte 0 @ 25
	.byte 0 @ 26
	.byte 0 @ 27
	.byte 0 @ 28
	.byte 0 @ 29
	.byte 0 @ 30
	.byte 0 @ 31
	.byte 0 @ 32
	.byte 0 @ 33
	.byte 0 @ 34
	.byte 0 @ 35
	.byte 0 @ 36
	.byte 0 @ 37
	.byte 0 @ 38
	.byte 0 @ 39
	.byte 0 @ 40
	.byte 0 @ 41
	.byte 0 @ 42
	.byte 0 @ 43
	.byte 0 @ 44
	.byte 0 @ 45
	.byte 0 @ 46
	.byte 0 @ 47
	.byte 0 @ 48
	.byte 0 @ 49
	.byte 0 @ 50
	.byte 0 @ 51
	.byte 0 @ 52
	.byte 0 @ 53
	.byte 0 @ 54
	.byte 0 @ 55
	.byte 0 @ 56
	.byte 0 @ 57
	.byte 0 @ 58
	.byte 0 @ 59
	.byte 1 @ 60
	.byte 1 @ 61
	.byte 1 @ 62
	.byte 1 @ 63
	.byte 1 @ 64
	.byte 1 @ 65
	.byte 1 @ 66
	.byte 1 @ 67
	.byte 1 @ 68
	.byte 1 @ 69
	.byte 1 @ 70
	.byte 1 @ 71
	.byte 1 @ 72
	.byte 1 @ 73
	.byte 1 @ 74
	.byte 1 @ 75
	.byte 1 @ 76
	.byte 1 @ 77
	.byte 2 @ 78
	.byte 2 @ 79
	.byte 2 @ 80
	.byte 2 @ 81
	.byte 2 @ 82
	.byte 2 @ 83
	.byte 2 @ 84
	.byte 2 @ 85
	.byte 2 @ 86
	.byte 2 @ 87
	.byte 2 @ 88
	.byte 2 @ 89
	.byte 3 @ 90
	.byte 3 @ 91
	.byte 3 @ 92
	.byte 3 @ 93
	.byte 3 @ 94
	.byte 3 @ 95
	.byte 3 @ 96
	.byte 3 @ 97
	.byte 3 @ 98
	.byte 3 @ 99
	.byte 3 @ 100
	.byte 3 @ 101
	.byte 3 @ 102
	.byte 3 @ 103
	.byte 3 @ 104
	.byte 3 @ 105
	.byte 3 @ 106
	.byte 3 @ 107
	.byte 3 @ 108
	.byte 3 @ 109
	.byte 3 @ 110
	.byte 3 @ 111
	.byte 3 @ 112
	.byte 3 @ 113
	.byte 3 @ 114
	.byte 3 @ 115
	.byte 3 @ 116
	.byte 3 @ 117
	.byte 3 @ 118
	.byte 3 @ 119
	.byte 3 @ 120
	.byte 3 @ 121
	.byte 3 @ 122
	.byte 3 @ 123
	.byte 3 @ 124
	.byte 3 @ 125
	.byte 3 @ 126
	.byte 3 @ 127

.set dppt_KeySplitTable17, . - 0    @ | 59
	.byte 0 @  0
	.byte 0 @  1
	.byte 0 @  2
	.byte 0 @  3
	.byte 0 @  4
	.byte 0 @  5
	.byte 0 @  6
	.byte 0 @  7
	.byte 0 @  8
	.byte 0 @  9
	.byte 0 @ 10
	.byte 0 @ 11
	.byte 0 @ 12
	.byte 0 @ 13
	.byte 0 @ 14
	.byte 0 @ 15
	.byte 0 @ 16
	.byte 0 @ 17
	.byte 0 @ 18
	.byte 0 @ 19
	.byte 0 @ 20
	.byte 0 @ 21
	.byte 0 @ 22
	.byte 0 @ 23
	.byte 0 @ 24
	.byte 0 @ 25
	.byte 0 @ 26
	.byte 0 @ 27
	.byte 0 @ 28
	.byte 0 @ 29
	.byte 0 @ 30
	.byte 0 @ 31
	.byte 0 @ 32
	.byte 0 @ 33
	.byte 0 @ 34
	.byte 0 @ 35
	.byte 0 @ 36
	.byte 0 @ 37
	.byte 0 @ 38
	.byte 0 @ 39
	.byte 0 @ 40
	.byte 0 @ 41
	.byte 0 @ 42
	.byte 0 @ 43
	.byte 0 @ 44
	.byte 0 @ 45
	.byte 0 @ 46
	.byte 0 @ 47
	.byte 0 @ 48
	.byte 0 @ 49
	.byte 0 @ 50
	.byte 0 @ 51
	.byte 0 @ 52
	.byte 0 @ 53
	.byte 0 @ 54
	.byte 0 @ 55
	.byte 0 @ 56
	.byte 0 @ 57
	.byte 0 @ 58
	.byte 0 @ 59
	.byte 1 @ 60
	.byte 1 @ 61
	.byte 1 @ 62
	.byte 1 @ 63
	.byte 1 @ 64
	.byte 1 @ 65
	.byte 1 @ 66
	.byte 1 @ 67
	.byte 1 @ 68
	.byte 1 @ 69
	.byte 1 @ 70
	.byte 1 @ 71
	.byte 1 @ 72
	.byte 1 @ 73
	.byte 1 @ 74
	.byte 1 @ 75
	.byte 1 @ 76
	.byte 1 @ 77
	.byte 1 @ 78
	.byte 1 @ 79
	.byte 1 @ 80
	.byte 1 @ 81
	.byte 1 @ 82
	.byte 1 @ 83
	.byte 1 @ 84
	.byte 1 @ 85
	.byte 1 @ 86
	.byte 1 @ 87
	.byte 1 @ 88
	.byte 1 @ 89
	.byte 1 @ 90
	.byte 1 @ 91
	.byte 1 @ 92
	.byte 1 @ 93
	.byte 1 @ 94
	.byte 1 @ 95
	.byte 1 @ 96
	.byte 1 @ 97
	.byte 1 @ 98
	.byte 1 @ 99
	.byte 1 @ 100
	.byte 1 @ 101
	.byte 1 @ 102
	.byte 1 @ 103
	.byte 1 @ 104
	.byte 1 @ 105
	.byte 1 @ 106
	.byte 1 @ 107
	.byte 1 @ 108
	.byte 1 @ 109
	.byte 1 @ 110
	.byte 1 @ 111
	.byte 1 @ 112
	.byte 1 @ 113
	.byte 1 @ 114
	.byte 1 @ 115
	.byte 1 @ 116
	.byte 1 @ 117
	.byte 1 @ 118
	.byte 1 @ 119
	.byte 1 @ 120
	.byte 1 @ 121
	.byte 1 @ 122
	.byte 1 @ 123
	.byte 1 @ 124
	.byte 1 @ 125
	.byte 1 @ 126
	.byte 1 @ 127

.set dppt_KeySplitTable18, . - 0    @ | 35 | 47 | 59
	.byte 0 @  0
	.byte 0 @  1
	.byte 0 @  2
	.byte 0 @  3
	.byte 0 @  4
	.byte 0 @  5
	.byte 0 @  6
	.byte 0 @  7
	.byte 0 @  8
	.byte 0 @  9
	.byte 0 @ 10
	.byte 0 @ 11
	.byte 0 @ 12
	.byte 0 @ 13
	.byte 0 @ 14
	.byte 0 @ 15
	.byte 0 @ 16
	.byte 0 @ 17
	.byte 0 @ 18
	.byte 0 @ 19
	.byte 0 @ 20
	.byte 0 @ 21
	.byte 0 @ 22
	.byte 0 @ 23
	.byte 0 @ 24
	.byte 0 @ 25
	.byte 0 @ 26
	.byte 0 @ 27
	.byte 0 @ 28
	.byte 0 @ 29
	.byte 0 @ 30
	.byte 0 @ 31
	.byte 0 @ 32
	.byte 0 @ 33
	.byte 0 @ 34
	.byte 0 @ 35
	.byte 1 @ 36
	.byte 1 @ 37
	.byte 1 @ 38
	.byte 1 @ 39
	.byte 1 @ 40
	.byte 1 @ 41
	.byte 1 @ 42
	.byte 1 @ 43
	.byte 1 @ 44
	.byte 1 @ 45
	.byte 1 @ 46
	.byte 1 @ 47
	.byte 2 @ 48
	.byte 2 @ 49
	.byte 2 @ 50
	.byte 2 @ 51
	.byte 2 @ 52
	.byte 2 @ 53
	.byte 2 @ 54
	.byte 2 @ 55
	.byte 2 @ 56
	.byte 2 @ 57
	.byte 2 @ 58
	.byte 2 @ 59
	.byte 3 @ 60
	.byte 3 @ 61
	.byte 3 @ 62
	.byte 3 @ 63
	.byte 3 @ 64
	.byte 3 @ 65
	.byte 3 @ 66
	.byte 3 @ 67
	.byte 3 @ 68
	.byte 3 @ 69
	.byte 3 @ 70
	.byte 3 @ 71
	.byte 3 @ 72
	.byte 3 @ 73
	.byte 3 @ 74
	.byte 3 @ 75
	.byte 3 @ 76
	.byte 3 @ 77
	.byte 3 @ 78
	.byte 3 @ 79
	.byte 3 @ 80
	.byte 3 @ 81
	.byte 3 @ 82
	.byte 3 @ 83
	.byte 3 @ 84
	.byte 3 @ 85
	.byte 3 @ 86
	.byte 3 @ 87
	.byte 3 @ 88
	.byte 3 @ 89
	.byte 3 @ 90
	.byte 3 @ 91
	.byte 3 @ 92
	.byte 3 @ 93
	.byte 3 @ 94
	.byte 3 @ 95
	.byte 3 @ 96
	.byte 3 @ 97
	.byte 3 @ 98
	.byte 3 @ 99
	.byte 3 @ 100
	.byte 3 @ 101
	.byte 3 @ 102
	.byte 3 @ 103
	.byte 3 @ 104
	.byte 3 @ 105
	.byte 3 @ 106
	.byte 3 @ 107
	.byte 3 @ 108
	.byte 3 @ 109
	.byte 3 @ 110
	.byte 3 @ 111
	.byte 3 @ 112
	.byte 3 @ 113
	.byte 3 @ 114
	.byte 3 @ 115
	.byte 3 @ 116
	.byte 3 @ 117
	.byte 3 @ 118
	.byte 3 @ 119
	.byte 3 @ 120
	.byte 3 @ 121
	.byte 3 @ 122
	.byte 3 @ 123
	.byte 3 @ 124
	.byte 3 @ 125
	.byte 3 @ 126
	.byte 3 @ 127

.set dppt_KeySplitTable19, . - 0    @ | 45 | 57 | 69
	.byte 0 @  0
	.byte 0 @  1
	.byte 0 @  2
	.byte 0 @  3
	.byte 0 @  4
	.byte 0 @  5
	.byte 0 @  6
	.byte 0 @  7
	.byte 0 @  8
	.byte 0 @  9
	.byte 0 @ 10
	.byte 0 @ 11
	.byte 0 @ 12
	.byte 0 @ 13
	.byte 0 @ 14
	.byte 0 @ 15
	.byte 0 @ 16
	.byte 0 @ 17
	.byte 0 @ 18
	.byte 0 @ 19
	.byte 0 @ 20
	.byte 0 @ 21
	.byte 0 @ 22
	.byte 0 @ 23
	.byte 0 @ 24
	.byte 0 @ 25
	.byte 0 @ 26
	.byte 0 @ 27
	.byte 0 @ 28
	.byte 0 @ 29
	.byte 0 @ 30
	.byte 0 @ 31
	.byte 0 @ 32
	.byte 0 @ 33
	.byte 0 @ 34
	.byte 0 @ 35
	.byte 0 @ 36
	.byte 0 @ 37
	.byte 0 @ 38
	.byte 0 @ 39
	.byte 0 @ 40
	.byte 0 @ 41
	.byte 0 @ 42
	.byte 0 @ 43
	.byte 0 @ 44
	.byte 0 @ 45
	.byte 1 @ 46
	.byte 1 @ 47
	.byte 1 @ 48
	.byte 1 @ 49
	.byte 1 @ 50
	.byte 1 @ 51
	.byte 1 @ 52
	.byte 1 @ 53
	.byte 1 @ 54
	.byte 1 @ 55
	.byte 1 @ 56
	.byte 1 @ 57
	.byte 2 @ 58
	.byte 2 @ 59
	.byte 2 @ 60
	.byte 2 @ 61
	.byte 2 @ 62
	.byte 2 @ 63
	.byte 2 @ 64
	.byte 2 @ 65
	.byte 2 @ 66
	.byte 2 @ 67
	.byte 2 @ 68
	.byte 2 @ 69
	.byte 3 @ 70
	.byte 3 @ 71
	.byte 3 @ 72
	.byte 3 @ 73
	.byte 3 @ 74
	.byte 3 @ 75
	.byte 3 @ 76
	.byte 3 @ 77
	.byte 3 @ 78
	.byte 3 @ 79
	.byte 3 @ 80
	.byte 3 @ 81
	.byte 3 @ 82
	.byte 3 @ 83
	.byte 3 @ 84
	.byte 3 @ 85
	.byte 3 @ 86
	.byte 3 @ 87
	.byte 3 @ 88
	.byte 3 @ 89
	.byte 3 @ 90
	.byte 3 @ 91
	.byte 3 @ 92
	.byte 3 @ 93
	.byte 3 @ 94
	.byte 3 @ 95
	.byte 3 @ 96
	.byte 3 @ 97
	.byte 3 @ 98
	.byte 3 @ 99
	.byte 3 @ 100
	.byte 3 @ 101
	.byte 3 @ 102
	.byte 3 @ 103
	.byte 3 @ 104
	.byte 3 @ 105
	.byte 3 @ 106
	.byte 3 @ 107
	.byte 3 @ 108
	.byte 3 @ 109
	.byte 3 @ 110
	.byte 3 @ 111
	.byte 3 @ 112
	.byte 3 @ 113
	.byte 3 @ 114
	.byte 3 @ 115
	.byte 3 @ 116
	.byte 3 @ 117
	.byte 3 @ 118
	.byte 3 @ 119
	.byte 3 @ 120
	.byte 3 @ 121
	.byte 3 @ 122
	.byte 3 @ 123
	.byte 3 @ 124
	.byte 3 @ 125
	.byte 3 @ 126
	.byte 3 @ 127

.set dppt_KeySplitTable20, . - 0    @ | 47 | 59
	.byte 0 @  0
	.byte 0 @  1
	.byte 0 @  2
	.byte 0 @  3
	.byte 0 @  4
	.byte 0 @  5
	.byte 0 @  6
	.byte 0 @  7
	.byte 0 @  8
	.byte 0 @  9
	.byte 0 @ 10
	.byte 0 @ 11
	.byte 0 @ 12
	.byte 0 @ 13
	.byte 0 @ 14
	.byte 0 @ 15
	.byte 0 @ 16
	.byte 0 @ 17
	.byte 0 @ 18
	.byte 0 @ 19
	.byte 0 @ 20
	.byte 0 @ 21
	.byte 0 @ 22
	.byte 0 @ 23
	.byte 0 @ 24
	.byte 0 @ 25
	.byte 0 @ 26
	.byte 0 @ 27
	.byte 0 @ 28
	.byte 0 @ 29
	.byte 0 @ 30
	.byte 0 @ 31
	.byte 0 @ 32
	.byte 0 @ 33
	.byte 0 @ 34
	.byte 0 @ 35
	.byte 0 @ 36
	.byte 0 @ 37
	.byte 0 @ 38
	.byte 0 @ 39
	.byte 0 @ 40
	.byte 0 @ 41
	.byte 0 @ 42
	.byte 0 @ 43
	.byte 0 @ 44
	.byte 0 @ 45
	.byte 0 @ 46
	.byte 0 @ 47
	.byte 1 @ 48
	.byte 1 @ 49
	.byte 1 @ 50
	.byte 1 @ 51
	.byte 1 @ 52
	.byte 1 @ 53
	.byte 1 @ 54
	.byte 1 @ 55
	.byte 1 @ 56
	.byte 1 @ 57
	.byte 1 @ 58
	.byte 1 @ 59
	.byte 2 @ 60
	.byte 2 @ 61
	.byte 2 @ 62
	.byte 2 @ 63
	.byte 2 @ 64
	.byte 2 @ 65
	.byte 2 @ 66
	.byte 2 @ 67
	.byte 2 @ 68
	.byte 2 @ 69
	.byte 2 @ 70
	.byte 2 @ 71
	.byte 2 @ 72
	.byte 2 @ 73
	.byte 2 @ 74
	.byte 2 @ 75
	.byte 2 @ 76
	.byte 2 @ 77
	.byte 2 @ 78
	.byte 2 @ 79
	.byte 2 @ 80
	.byte 2 @ 81
	.byte 2 @ 82
	.byte 2 @ 83
	.byte 2 @ 84
	.byte 2 @ 85
	.byte 2 @ 86
	.byte 2 @ 87
	.byte 2 @ 88
	.byte 2 @ 89
	.byte 2 @ 90
	.byte 2 @ 91
	.byte 2 @ 92
	.byte 2 @ 93
	.byte 2 @ 94
	.byte 2 @ 95
	.byte 2 @ 96
	.byte 2 @ 97
	.byte 2 @ 98
	.byte 2 @ 99
	.byte 2 @ 100
	.byte 2 @ 101
	.byte 2 @ 102
	.byte 2 @ 103
	.byte 2 @ 104
	.byte 2 @ 105
	.byte 2 @ 106
	.byte 2 @ 107
	.byte 2 @ 108
	.byte 2 @ 109
	.byte 2 @ 110
	.byte 2 @ 111
	.byte 2 @ 112
	.byte 2 @ 113
	.byte 2 @ 114
	.byte 2 @ 115
	.byte 2 @ 116
	.byte 2 @ 117
	.byte 2 @ 118
	.byte 2 @ 119
	.byte 2 @ 120
	.byte 2 @ 121
	.byte 2 @ 122
	.byte 2 @ 123
	.byte 2 @ 124
	.byte 2 @ 125
	.byte 2 @ 126
	.byte 2 @ 127

.set dppt_KeySplitTable21, . - 0    @ | 47 | 60 | 72 | 79
	.byte 0 @  0
	.byte 0 @  1
	.byte 0 @  2
	.byte 0 @  3
	.byte 0 @  4
	.byte 0 @  5
	.byte 0 @  6
	.byte 0 @  7
	.byte 0 @  8
	.byte 0 @  9
	.byte 0 @ 10
	.byte 0 @ 11
	.byte 0 @ 12
	.byte 0 @ 13
	.byte 0 @ 14
	.byte 0 @ 15
	.byte 0 @ 16
	.byte 0 @ 17
	.byte 0 @ 18
	.byte 0 @ 19
	.byte 0 @ 20
	.byte 0 @ 21
	.byte 0 @ 22
	.byte 0 @ 23
	.byte 0 @ 24
	.byte 0 @ 25
	.byte 0 @ 26
	.byte 0 @ 27
	.byte 0 @ 28
	.byte 0 @ 29
	.byte 0 @ 30
	.byte 0 @ 31
	.byte 0 @ 32
	.byte 0 @ 33
	.byte 0 @ 34
	.byte 0 @ 35
	.byte 0 @ 36
	.byte 0 @ 37
	.byte 0 @ 38
	.byte 0 @ 39
	.byte 0 @ 40
	.byte 0 @ 41
	.byte 0 @ 42
	.byte 0 @ 43
	.byte 0 @ 44
	.byte 0 @ 45
	.byte 0 @ 46
	.byte 0 @ 47
	.byte 1 @ 48
	.byte 1 @ 49
	.byte 1 @ 50
	.byte 1 @ 51
	.byte 1 @ 52
	.byte 1 @ 53
	.byte 1 @ 54
	.byte 1 @ 55
	.byte 1 @ 56
	.byte 1 @ 57
	.byte 1 @ 58
	.byte 1 @ 59
	.byte 1 @ 60
	.byte 2 @ 61
	.byte 2 @ 62
	.byte 2 @ 63
	.byte 2 @ 64
	.byte 2 @ 65
	.byte 2 @ 66
	.byte 2 @ 67
	.byte 2 @ 68
	.byte 2 @ 69
	.byte 2 @ 70
	.byte 2 @ 71
	.byte 2 @ 72
	.byte 3 @ 73
	.byte 3 @ 74
	.byte 3 @ 75
	.byte 3 @ 76
	.byte 3 @ 77
	.byte 3 @ 78
	.byte 3 @ 79
	.byte 4 @ 80
	.byte 4 @ 81
	.byte 4 @ 82
	.byte 4 @ 83
	.byte 4 @ 84
	.byte 4 @ 85
	.byte 4 @ 86
	.byte 4 @ 87
	.byte 4 @ 88
	.byte 4 @ 89
	.byte 4 @ 90
	.byte 4 @ 91
	.byte 4 @ 92
	.byte 4 @ 93
	.byte 4 @ 94
	.byte 4 @ 95
	.byte 4 @ 96
	.byte 4 @ 97
	.byte 4 @ 98
	.byte 4 @ 99
	.byte 4 @ 100
	.byte 4 @ 101
	.byte 4 @ 102
	.byte 4 @ 103
	.byte 4 @ 104
	.byte 4 @ 105
	.byte 4 @ 106
	.byte 4 @ 107
	.byte 4 @ 108
	.byte 4 @ 109
	.byte 4 @ 110
	.byte 4 @ 111
	.byte 4 @ 112
	.byte 4 @ 113
	.byte 4 @ 114
	.byte 4 @ 115
	.byte 4 @ 116
	.byte 4 @ 117
	.byte 4 @ 118
	.byte 4 @ 119
	.byte 4 @ 120
	.byte 4 @ 121
	.byte 4 @ 122
	.byte 4 @ 123
	.byte 4 @ 124
	.byte 4 @ 125
	.byte 4 @ 126
	.byte 4 @ 127

.set dppt_KeySplitTable22, . - 0    @ | 43 | 50
	.byte 0 @  0
	.byte 0 @  1
	.byte 0 @  2
	.byte 0 @  3
	.byte 0 @  4
	.byte 0 @  5
	.byte 0 @  6
	.byte 0 @  7
	.byte 0 @  8
	.byte 0 @  9
	.byte 0 @ 10
	.byte 0 @ 11
	.byte 0 @ 12
	.byte 0 @ 13
	.byte 0 @ 14
	.byte 0 @ 15
	.byte 0 @ 16
	.byte 0 @ 17
	.byte 0 @ 18
	.byte 0 @ 19
	.byte 0 @ 20
	.byte 0 @ 21
	.byte 0 @ 22
	.byte 0 @ 23
	.byte 0 @ 24
	.byte 0 @ 25
	.byte 0 @ 26
	.byte 0 @ 27
	.byte 0 @ 28
	.byte 0 @ 29
	.byte 0 @ 30
	.byte 0 @ 31
	.byte 0 @ 32
	.byte 0 @ 33
	.byte 0 @ 34
	.byte 0 @ 35
	.byte 0 @ 36
	.byte 0 @ 37
	.byte 0 @ 38
	.byte 0 @ 39
	.byte 0 @ 40
	.byte 0 @ 41
	.byte 0 @ 42
	.byte 0 @ 43
	.byte 1 @ 44
	.byte 1 @ 45
	.byte 1 @ 46
	.byte 1 @ 47
	.byte 1 @ 48
	.byte 1 @ 49
	.byte 1 @ 50
	.byte 2 @ 51
	.byte 2 @ 52
	.byte 2 @ 53
	.byte 2 @ 54
	.byte 2 @ 55
	.byte 2 @ 56
	.byte 2 @ 57
	.byte 2 @ 58
	.byte 2 @ 59
	.byte 2 @ 60
	.byte 2 @ 61
	.byte 2 @ 62
	.byte 2 @ 63
	.byte 2 @ 64
	.byte 2 @ 65
	.byte 2 @ 66
	.byte 2 @ 67
	.byte 2 @ 68
	.byte 2 @ 69
	.byte 2 @ 70
	.byte 2 @ 71
	.byte 2 @ 72
	.byte 2 @ 73
	.byte 2 @ 74
	.byte 2 @ 75
	.byte 2 @ 76
	.byte 2 @ 77
	.byte 2 @ 78
	.byte 2 @ 79
	.byte 2 @ 80
	.byte 2 @ 81
	.byte 2 @ 82
	.byte 2 @ 83
	.byte 2 @ 84
	.byte 2 @ 85
	.byte 2 @ 86
	.byte 2 @ 87
	.byte 2 @ 88
	.byte 2 @ 89
	.byte 2 @ 90
	.byte 2 @ 91
	.byte 2 @ 92
	.byte 2 @ 93
	.byte 2 @ 94
	.byte 2 @ 95
	.byte 2 @ 96
	.byte 2 @ 97
	.byte 2 @ 98
	.byte 2 @ 99
	.byte 2 @ 100
	.byte 2 @ 101
	.byte 2 @ 102
	.byte 2 @ 103
	.byte 2 @ 104
	.byte 2 @ 105
	.byte 2 @ 106
	.byte 2 @ 107
	.byte 2 @ 108
	.byte 2 @ 109
	.byte 2 @ 110
	.byte 2 @ 111
	.byte 2 @ 112
	.byte 2 @ 113
	.byte 2 @ 114
	.byte 2 @ 115
	.byte 2 @ 116
	.byte 2 @ 117
	.byte 2 @ 118
	.byte 2 @ 119
	.byte 2 @ 120
	.byte 2 @ 121
	.byte 2 @ 122
	.byte 2 @ 123
	.byte 2 @ 124
	.byte 2 @ 125
	.byte 2 @ 126
	.byte 2 @ 127

.set dppt_KeySplitTable23, . - 0    @ | 34 | 47
	.byte 0 @  0
	.byte 0 @  1
	.byte 0 @  2
	.byte 0 @  3
	.byte 0 @  4
	.byte 0 @  5
	.byte 0 @  6
	.byte 0 @  7
	.byte 0 @  8
	.byte 0 @  9
	.byte 0 @ 10
	.byte 0 @ 11
	.byte 0 @ 12
	.byte 0 @ 13
	.byte 0 @ 14
	.byte 0 @ 15
	.byte 0 @ 16
	.byte 0 @ 17
	.byte 0 @ 18
	.byte 0 @ 19
	.byte 0 @ 20
	.byte 0 @ 21
	.byte 0 @ 22
	.byte 0 @ 23
	.byte 0 @ 24
	.byte 0 @ 25
	.byte 0 @ 26
	.byte 0 @ 27
	.byte 0 @ 28
	.byte 0 @ 29
	.byte 0 @ 30
	.byte 0 @ 31
	.byte 0 @ 32
	.byte 0 @ 33
	.byte 0 @ 34
	.byte 1 @ 35
	.byte 1 @ 36
	.byte 1 @ 37
	.byte 1 @ 38
	.byte 1 @ 39
	.byte 1 @ 40
	.byte 1 @ 41
	.byte 1 @ 42
	.byte 1 @ 43
	.byte 1 @ 44
	.byte 1 @ 45
	.byte 1 @ 46
	.byte 1 @ 47
	.byte 2 @ 48
	.byte 2 @ 49
	.byte 2 @ 50
	.byte 2 @ 51
	.byte 2 @ 52
	.byte 2 @ 53
	.byte 2 @ 54
	.byte 2 @ 55
	.byte 2 @ 56
	.byte 2 @ 57
	.byte 2 @ 58
	.byte 2 @ 59
	.byte 2 @ 60
	.byte 2 @ 61
	.byte 2 @ 62
	.byte 2 @ 63
	.byte 2 @ 64
	.byte 2 @ 65
	.byte 2 @ 66
	.byte 2 @ 67
	.byte 2 @ 68
	.byte 2 @ 69
	.byte 2 @ 70
	.byte 2 @ 71
	.byte 2 @ 72
	.byte 2 @ 73
	.byte 2 @ 74
	.byte 2 @ 75
	.byte 2 @ 76
	.byte 2 @ 77
	.byte 2 @ 78
	.byte 2 @ 79
	.byte 2 @ 80
	.byte 2 @ 81
	.byte 2 @ 82
	.byte 2 @ 83
	.byte 2 @ 84
	.byte 2 @ 85
	.byte 2 @ 86
	.byte 2 @ 87
	.byte 2 @ 88
	.byte 2 @ 89
	.byte 2 @ 90
	.byte 2 @ 91
	.byte 2 @ 92
	.byte 2 @ 93
	.byte 2 @ 94
	.byte 2 @ 95
	.byte 2 @ 96
	.byte 2 @ 97
	.byte 2 @ 98
	.byte 2 @ 99
	.byte 2 @ 100
	.byte 2 @ 101
	.byte 2 @ 102
	.byte 2 @ 103
	.byte 2 @ 104
	.byte 2 @ 105
	.byte 2 @ 106
	.byte 2 @ 107
	.byte 2 @ 108
	.byte 2 @ 109
	.byte 2 @ 110
	.byte 2 @ 111
	.byte 2 @ 112
	.byte 2 @ 113
	.byte 2 @ 114
	.byte 2 @ 115
	.byte 2 @ 116
	.byte 2 @ 117
	.byte 2 @ 118
	.byte 2 @ 119
	.byte 2 @ 120
	.byte 2 @ 121
	.byte 2 @ 122
	.byte 2 @ 123
	.byte 2 @ 124
	.byte 2 @ 125
	.byte 2 @ 126
	.byte 2 @ 127

.set dppt_KeySplitTable24, . - 0    @ | 47 | 69 | 88
	.byte 0 @  0
	.byte 0 @  1
	.byte 0 @  2
	.byte 0 @  3
	.byte 0 @  4
	.byte 0 @  5
	.byte 0 @  6
	.byte 0 @  7
	.byte 0 @  8
	.byte 0 @  9
	.byte 0 @ 10
	.byte 0 @ 11
	.byte 0 @ 12
	.byte 0 @ 13
	.byte 0 @ 14
	.byte 0 @ 15
	.byte 0 @ 16
	.byte 0 @ 17
	.byte 0 @ 18
	.byte 0 @ 19
	.byte 0 @ 20
	.byte 0 @ 21
	.byte 0 @ 22
	.byte 0 @ 23
	.byte 0 @ 24
	.byte 0 @ 25
	.byte 0 @ 26
	.byte 0 @ 27
	.byte 0 @ 28
	.byte 0 @ 29
	.byte 0 @ 30
	.byte 0 @ 31
	.byte 0 @ 32
	.byte 0 @ 33
	.byte 0 @ 34
	.byte 0 @ 35
	.byte 0 @ 36
	.byte 0 @ 37
	.byte 0 @ 38
	.byte 0 @ 39
	.byte 0 @ 40
	.byte 0 @ 41
	.byte 0 @ 42
	.byte 0 @ 43
	.byte 0 @ 44
	.byte 0 @ 45
	.byte 0 @ 46
	.byte 0 @ 47
	.byte 1 @ 48
	.byte 1 @ 49
	.byte 1 @ 50
	.byte 1 @ 51
	.byte 1 @ 52
	.byte 1 @ 53
	.byte 1 @ 54
	.byte 1 @ 55
	.byte 1 @ 56
	.byte 1 @ 57
	.byte 1 @ 58
	.byte 1 @ 59
	.byte 1 @ 60
	.byte 1 @ 61
	.byte 1 @ 62
	.byte 1 @ 63
	.byte 1 @ 64
	.byte 1 @ 65
	.byte 1 @ 66
	.byte 1 @ 67
	.byte 1 @ 68
	.byte 1 @ 69
	.byte 2 @ 70
	.byte 2 @ 71
	.byte 2 @ 72
	.byte 2 @ 73
	.byte 2 @ 74
	.byte 2 @ 75
	.byte 2 @ 76
	.byte 2 @ 77
	.byte 2 @ 78
	.byte 2 @ 79
	.byte 2 @ 80
	.byte 2 @ 81
	.byte 2 @ 82
	.byte 2 @ 83
	.byte 2 @ 84
	.byte 2 @ 85
	.byte 2 @ 86
	.byte 2 @ 87
	.byte 2 @ 88
	.byte 3 @ 89
	.byte 3 @ 90
	.byte 3 @ 91
	.byte 3 @ 92
	.byte 3 @ 93
	.byte 3 @ 94
	.byte 3 @ 95
	.byte 3 @ 96
	.byte 3 @ 97
	.byte 3 @ 98
	.byte 3 @ 99
	.byte 3 @ 100
	.byte 3 @ 101
	.byte 3 @ 102
	.byte 3 @ 103
	.byte 3 @ 104
	.byte 3 @ 105
	.byte 3 @ 106
	.byte 3 @ 107
	.byte 3 @ 108
	.byte 3 @ 109
	.byte 3 @ 110
	.byte 3 @ 111
	.byte 3 @ 112
	.byte 3 @ 113
	.byte 3 @ 114
	.byte 3 @ 115
	.byte 3 @ 116
	.byte 3 @ 117
	.byte 3 @ 118
	.byte 3 @ 119
	.byte 3 @ 120
	.byte 3 @ 121
	.byte 3 @ 122
	.byte 3 @ 123
	.byte 3 @ 124
	.byte 3 @ 125
	.byte 3 @ 126
	.byte 3 @ 127

.set dppt_KeySplitTable25, . - 0    @ | 71
	.byte 0 @  0
	.byte 0 @  1
	.byte 0 @  2
	.byte 0 @  3
	.byte 0 @  4
	.byte 0 @  5
	.byte 0 @  6
	.byte 0 @  7
	.byte 0 @  8
	.byte 0 @  9
	.byte 0 @ 10
	.byte 0 @ 11
	.byte 0 @ 12
	.byte 0 @ 13
	.byte 0 @ 14
	.byte 0 @ 15
	.byte 0 @ 16
	.byte 0 @ 17
	.byte 0 @ 18
	.byte 0 @ 19
	.byte 0 @ 20
	.byte 0 @ 21
	.byte 0 @ 22
	.byte 0 @ 23
	.byte 0 @ 24
	.byte 0 @ 25
	.byte 0 @ 26
	.byte 0 @ 27
	.byte 0 @ 28
	.byte 0 @ 29
	.byte 0 @ 30
	.byte 0 @ 31
	.byte 0 @ 32
	.byte 0 @ 33
	.byte 0 @ 34
	.byte 0 @ 35
	.byte 0 @ 36
	.byte 0 @ 37
	.byte 0 @ 38
	.byte 0 @ 39
	.byte 0 @ 40
	.byte 0 @ 41
	.byte 0 @ 42
	.byte 0 @ 43
	.byte 0 @ 44
	.byte 0 @ 45
	.byte 0 @ 46
	.byte 0 @ 47
	.byte 0 @ 48
	.byte 0 @ 49
	.byte 0 @ 50
	.byte 0 @ 51
	.byte 0 @ 52
	.byte 0 @ 53
	.byte 0 @ 54
	.byte 0 @ 55
	.byte 0 @ 56
	.byte 0 @ 57
	.byte 0 @ 58
	.byte 0 @ 59
	.byte 0 @ 60
	.byte 0 @ 61
	.byte 0 @ 62
	.byte 0 @ 63
	.byte 0 @ 64
	.byte 0 @ 65
	.byte 0 @ 66
	.byte 0 @ 67
	.byte 0 @ 68
	.byte 0 @ 69
	.byte 0 @ 70
	.byte 0 @ 71
	.byte 1 @ 72
	.byte 1 @ 73
	.byte 1 @ 74
	.byte 1 @ 75
	.byte 1 @ 76
	.byte 1 @ 77
	.byte 1 @ 78
	.byte 1 @ 79
	.byte 1 @ 80
	.byte 1 @ 81
	.byte 1 @ 82
	.byte 1 @ 83
	.byte 1 @ 84
	.byte 1 @ 85
	.byte 1 @ 86
	.byte 1 @ 87
	.byte 1 @ 88
	.byte 1 @ 89
	.byte 1 @ 90
	.byte 1 @ 91
	.byte 1 @ 92
	.byte 1 @ 93
	.byte 1 @ 94
	.byte 1 @ 95
	.byte 1 @ 96
	.byte 1 @ 97
	.byte 1 @ 98
	.byte 1 @ 99
	.byte 1 @ 100
	.byte 1 @ 101
	.byte 1 @ 102
	.byte 1 @ 103
	.byte 1 @ 104
	.byte 1 @ 105
	.byte 1 @ 106
	.byte 1 @ 107
	.byte 1 @ 108
	.byte 1 @ 109
	.byte 1 @ 110
	.byte 1 @ 111
	.byte 1 @ 112
	.byte 1 @ 113
	.byte 1 @ 114
	.byte 1 @ 115
	.byte 1 @ 116
	.byte 1 @ 117
	.byte 1 @ 118
	.byte 1 @ 119
	.byte 1 @ 120
	.byte 1 @ 121
	.byte 1 @ 122
	.byte 1 @ 123
	.byte 1 @ 124
	.byte 1 @ 125
	.byte 1 @ 126
	.byte 1 @ 127

.set dppt_KeySplitTable26, . - 0    @ | 71 | 83 | 95
	.byte 0 @  0
	.byte 0 @  1
	.byte 0 @  2
	.byte 0 @  3
	.byte 0 @  4
	.byte 0 @  5
	.byte 0 @  6
	.byte 0 @  7
	.byte 0 @  8
	.byte 0 @  9
	.byte 0 @ 10
	.byte 0 @ 11
	.byte 0 @ 12
	.byte 0 @ 13
	.byte 0 @ 14
	.byte 0 @ 15
	.byte 0 @ 16
	.byte 0 @ 17
	.byte 0 @ 18
	.byte 0 @ 19
	.byte 0 @ 20
	.byte 0 @ 21
	.byte 0 @ 22
	.byte 0 @ 23
	.byte 0 @ 24
	.byte 0 @ 25
	.byte 0 @ 26
	.byte 0 @ 27
	.byte 0 @ 28
	.byte 0 @ 29
	.byte 0 @ 30
	.byte 0 @ 31
	.byte 0 @ 32
	.byte 0 @ 33
	.byte 0 @ 34
	.byte 0 @ 35
	.byte 0 @ 36
	.byte 0 @ 37
	.byte 0 @ 38
	.byte 0 @ 39
	.byte 0 @ 40
	.byte 0 @ 41
	.byte 0 @ 42
	.byte 0 @ 43
	.byte 0 @ 44
	.byte 0 @ 45
	.byte 0 @ 46
	.byte 0 @ 47
	.byte 0 @ 48
	.byte 0 @ 49
	.byte 0 @ 50
	.byte 0 @ 51
	.byte 0 @ 52
	.byte 0 @ 53
	.byte 0 @ 54
	.byte 0 @ 55
	.byte 0 @ 56
	.byte 0 @ 57
	.byte 0 @ 58
	.byte 0 @ 59
	.byte 0 @ 60
	.byte 0 @ 61
	.byte 0 @ 62
	.byte 0 @ 63
	.byte 0 @ 64
	.byte 0 @ 65
	.byte 0 @ 66
	.byte 0 @ 67
	.byte 0 @ 68
	.byte 0 @ 69
	.byte 0 @ 70
	.byte 0 @ 71
	.byte 1 @ 72
	.byte 1 @ 73
	.byte 1 @ 74
	.byte 1 @ 75
	.byte 1 @ 76
	.byte 1 @ 77
	.byte 1 @ 78
	.byte 1 @ 79
	.byte 1 @ 80
	.byte 1 @ 81
	.byte 1 @ 82
	.byte 1 @ 83
	.byte 2 @ 84
	.byte 2 @ 85
	.byte 2 @ 86
	.byte 2 @ 87
	.byte 2 @ 88
	.byte 2 @ 89
	.byte 2 @ 90
	.byte 2 @ 91
	.byte 2 @ 92
	.byte 2 @ 93
	.byte 2 @ 94
	.byte 2 @ 95
	.byte 3 @ 96
	.byte 3 @ 97
	.byte 3 @ 98
	.byte 3 @ 99
	.byte 3 @ 100
	.byte 3 @ 101
	.byte 3 @ 102
	.byte 3 @ 103
	.byte 3 @ 104
	.byte 3 @ 105
	.byte 3 @ 106
	.byte 3 @ 107
	.byte 3 @ 108
	.byte 3 @ 109
	.byte 3 @ 110
	.byte 3 @ 111
	.byte 3 @ 112
	.byte 3 @ 113
	.byte 3 @ 114
	.byte 3 @ 115
	.byte 3 @ 116
	.byte 3 @ 117
	.byte 3 @ 118
	.byte 3 @ 119
	.byte 3 @ 120
	.byte 3 @ 121
	.byte 3 @ 122
	.byte 3 @ 123
	.byte 3 @ 124
	.byte 3 @ 125
	.byte 3 @ 126
	.byte 3 @ 127

.set dppt_KeySplitTable27, . - 0    @ | 48
	.byte 0 @  0
	.byte 0 @  1
	.byte 0 @  2
	.byte 0 @  3
	.byte 0 @  4
	.byte 0 @  5
	.byte 0 @  6
	.byte 0 @  7
	.byte 0 @  8
	.byte 0 @  9
	.byte 0 @ 10
	.byte 0 @ 11
	.byte 0 @ 12
	.byte 0 @ 13
	.byte 0 @ 14
	.byte 0 @ 15
	.byte 0 @ 16
	.byte 0 @ 17
	.byte 0 @ 18
	.byte 0 @ 19
	.byte 0 @ 20
	.byte 0 @ 21
	.byte 0 @ 22
	.byte 0 @ 23
	.byte 0 @ 24
	.byte 0 @ 25
	.byte 0 @ 26
	.byte 0 @ 27
	.byte 0 @ 28
	.byte 0 @ 29
	.byte 0 @ 30
	.byte 0 @ 31
	.byte 0 @ 32
	.byte 0 @ 33
	.byte 0 @ 34
	.byte 0 @ 35
	.byte 0 @ 36
	.byte 0 @ 37
	.byte 0 @ 38
	.byte 0 @ 39
	.byte 0 @ 40
	.byte 0 @ 41
	.byte 0 @ 42
	.byte 0 @ 43
	.byte 0 @ 44
	.byte 0 @ 45
	.byte 0 @ 46
	.byte 0 @ 47
	.byte 0 @ 48
	.byte 1 @ 49
	.byte 1 @ 50
	.byte 1 @ 51
	.byte 1 @ 52
	.byte 1 @ 53
	.byte 1 @ 54
	.byte 1 @ 55
	.byte 1 @ 56
	.byte 1 @ 57
	.byte 1 @ 58
	.byte 1 @ 59
	.byte 1 @ 60
	.byte 1 @ 61
	.byte 1 @ 62
	.byte 1 @ 63
	.byte 1 @ 64
	.byte 1 @ 65
	.byte 1 @ 66
	.byte 1 @ 67
	.byte 1 @ 68
	.byte 1 @ 69
	.byte 1 @ 70
	.byte 1 @ 71
	.byte 1 @ 72
	.byte 1 @ 73
	.byte 1 @ 74
	.byte 1 @ 75
	.byte 1 @ 76
	.byte 1 @ 77
	.byte 1 @ 78
	.byte 1 @ 79
	.byte 1 @ 80
	.byte 1 @ 81
	.byte 1 @ 82
	.byte 1 @ 83
	.byte 1 @ 84
	.byte 1 @ 85
	.byte 1 @ 86
	.byte 1 @ 87
	.byte 1 @ 88
	.byte 1 @ 89
	.byte 1 @ 90
	.byte 1 @ 91
	.byte 1 @ 92
	.byte 1 @ 93
	.byte 1 @ 94
	.byte 1 @ 95
	.byte 1 @ 96
	.byte 1 @ 97
	.byte 1 @ 98
	.byte 1 @ 99
	.byte 1 @ 100
	.byte 1 @ 101
	.byte 1 @ 102
	.byte 1 @ 103
	.byte 1 @ 104
	.byte 1 @ 105
	.byte 1 @ 106
	.byte 1 @ 107
	.byte 1 @ 108
	.byte 1 @ 109
	.byte 1 @ 110
	.byte 1 @ 111
	.byte 1 @ 112
	.byte 1 @ 113
	.byte 1 @ 114
	.byte 1 @ 115
	.byte 1 @ 116
	.byte 1 @ 117
	.byte 1 @ 118
	.byte 1 @ 119
	.byte 1 @ 120
	.byte 1 @ 121
	.byte 1 @ 122
	.byte 1 @ 123
	.byte 1 @ 124
	.byte 1 @ 125
	.byte 1 @ 126
	.byte 1 @ 127

.set dppt_KeySplitTable28, . - 0    @ | 43 | 53 | 69
	.byte 0 @  0
	.byte 0 @  1
	.byte 0 @  2
	.byte 0 @  3
	.byte 0 @  4
	.byte 0 @  5
	.byte 0 @  6
	.byte 0 @  7
	.byte 0 @  8
	.byte 0 @  9
	.byte 0 @ 10
	.byte 0 @ 11
	.byte 0 @ 12
	.byte 0 @ 13
	.byte 0 @ 14
	.byte 0 @ 15
	.byte 0 @ 16
	.byte 0 @ 17
	.byte 0 @ 18
	.byte 0 @ 19
	.byte 0 @ 20
	.byte 0 @ 21
	.byte 0 @ 22
	.byte 0 @ 23
	.byte 0 @ 24
	.byte 0 @ 25
	.byte 0 @ 26
	.byte 0 @ 27
	.byte 0 @ 28
	.byte 0 @ 29
	.byte 0 @ 30
	.byte 0 @ 31
	.byte 0 @ 32
	.byte 0 @ 33
	.byte 0 @ 34
	.byte 0 @ 35
	.byte 0 @ 36
	.byte 0 @ 37
	.byte 0 @ 38
	.byte 0 @ 39
	.byte 0 @ 40
	.byte 0 @ 41
	.byte 0 @ 42
	.byte 0 @ 43
	.byte 1 @ 44
	.byte 1 @ 45
	.byte 1 @ 46
	.byte 1 @ 47
	.byte 1 @ 48
	.byte 1 @ 49
	.byte 1 @ 50
	.byte 1 @ 51
	.byte 1 @ 52
	.byte 1 @ 53
	.byte 2 @ 54
	.byte 2 @ 55
	.byte 2 @ 56
	.byte 2 @ 57
	.byte 2 @ 58
	.byte 2 @ 59
	.byte 2 @ 60
	.byte 2 @ 61
	.byte 2 @ 62
	.byte 2 @ 63
	.byte 2 @ 64
	.byte 2 @ 65
	.byte 2 @ 66
	.byte 2 @ 67
	.byte 2 @ 68
	.byte 2 @ 69
	.byte 3 @ 70
	.byte 3 @ 71
	.byte 3 @ 72
	.byte 3 @ 73
	.byte 3 @ 74
	.byte 3 @ 75
	.byte 3 @ 76
	.byte 3 @ 77
	.byte 3 @ 78
	.byte 3 @ 79
	.byte 3 @ 80
	.byte 3 @ 81
	.byte 3 @ 82
	.byte 3 @ 83
	.byte 3 @ 84
	.byte 3 @ 85
	.byte 3 @ 86
	.byte 3 @ 87
	.byte 3 @ 88
	.byte 3 @ 89
	.byte 3 @ 90
	.byte 3 @ 91
	.byte 3 @ 92
	.byte 3 @ 93
	.byte 3 @ 94
	.byte 3 @ 95
	.byte 3 @ 96
	.byte 3 @ 97
	.byte 3 @ 98
	.byte 3 @ 99
	.byte 3 @ 100
	.byte 3 @ 101
	.byte 3 @ 102
	.byte 3 @ 103
	.byte 3 @ 104
	.byte 3 @ 105
	.byte 3 @ 106
	.byte 3 @ 107
	.byte 3 @ 108
	.byte 3 @ 109
	.byte 3 @ 110
	.byte 3 @ 111
	.byte 3 @ 112
	.byte 3 @ 113
	.byte 3 @ 114
	.byte 3 @ 115
	.byte 3 @ 116
	.byte 3 @ 117
	.byte 3 @ 118
	.byte 3 @ 119
	.byte 3 @ 120
	.byte 3 @ 121
	.byte 3 @ 122
	.byte 3 @ 123
	.byte 3 @ 124
	.byte 3 @ 125
	.byte 3 @ 126
	.byte 3 @ 127

.set dppt_KeySplitTable29, . - 0    @ | 64 | 84
	.byte 0 @  0
	.byte 0 @  1
	.byte 0 @  2
	.byte 0 @  3
	.byte 0 @  4
	.byte 0 @  5
	.byte 0 @  6
	.byte 0 @  7
	.byte 0 @  8
	.byte 0 @  9
	.byte 0 @ 10
	.byte 0 @ 11
	.byte 0 @ 12
	.byte 0 @ 13
	.byte 0 @ 14
	.byte 0 @ 15
	.byte 0 @ 16
	.byte 0 @ 17
	.byte 0 @ 18
	.byte 0 @ 19
	.byte 0 @ 20
	.byte 0 @ 21
	.byte 0 @ 22
	.byte 0 @ 23
	.byte 0 @ 24
	.byte 0 @ 25
	.byte 0 @ 26
	.byte 0 @ 27
	.byte 0 @ 28
	.byte 0 @ 29
	.byte 0 @ 30
	.byte 0 @ 31
	.byte 0 @ 32
	.byte 0 @ 33
	.byte 0 @ 34
	.byte 0 @ 35
	.byte 0 @ 36
	.byte 0 @ 37
	.byte 0 @ 38
	.byte 0 @ 39
	.byte 0 @ 40
	.byte 0 @ 41
	.byte 0 @ 42
	.byte 0 @ 43
	.byte 0 @ 44
	.byte 0 @ 45
	.byte 0 @ 46
	.byte 0 @ 47
	.byte 0 @ 48
	.byte 0 @ 49
	.byte 0 @ 50
	.byte 0 @ 51
	.byte 0 @ 52
	.byte 0 @ 53
	.byte 0 @ 54
	.byte 0 @ 55
	.byte 0 @ 56
	.byte 0 @ 57
	.byte 0 @ 58
	.byte 0 @ 59
	.byte 0 @ 60
	.byte 0 @ 61
	.byte 0 @ 62
	.byte 0 @ 63
	.byte 0 @ 64
	.byte 1 @ 65
	.byte 1 @ 66
	.byte 1 @ 67
	.byte 1 @ 68
	.byte 1 @ 69
	.byte 1 @ 70
	.byte 1 @ 71
	.byte 1 @ 72
	.byte 1 @ 73
	.byte 1 @ 74
	.byte 1 @ 75
	.byte 1 @ 76
	.byte 1 @ 77
	.byte 1 @ 78
	.byte 1 @ 79
	.byte 1 @ 80
	.byte 1 @ 81
	.byte 1 @ 82
	.byte 1 @ 83
	.byte 1 @ 84
	.byte 2 @ 85
	.byte 2 @ 86
	.byte 2 @ 87
	.byte 2 @ 88
	.byte 2 @ 89
	.byte 2 @ 90
	.byte 2 @ 91
	.byte 2 @ 92
	.byte 2 @ 93
	.byte 2 @ 94
	.byte 2 @ 95
	.byte 2 @ 96
	.byte 2 @ 97
	.byte 2 @ 98
	.byte 2 @ 99
	.byte 2 @ 100
	.byte 2 @ 101
	.byte 2 @ 102
	.byte 2 @ 103
	.byte 2 @ 104
	.byte 2 @ 105
	.byte 2 @ 106
	.byte 2 @ 107
	.byte 2 @ 108
	.byte 2 @ 109
	.byte 2 @ 110
	.byte 2 @ 111
	.byte 2 @ 112
	.byte 2 @ 113
	.byte 2 @ 114
	.byte 2 @ 115
	.byte 2 @ 116
	.byte 2 @ 117
	.byte 2 @ 118
	.byte 2 @ 119
	.byte 2 @ 120
	.byte 2 @ 121
	.byte 2 @ 122
	.byte 2 @ 123
	.byte 2 @ 124
	.byte 2 @ 125
	.byte 2 @ 126
	.byte 2 @ 127

.set dppt_KeySplitTable30, . - 0    @ | 52 | 62
	.byte 0 @  0
	.byte 0 @  1
	.byte 0 @  2
	.byte 0 @  3
	.byte 0 @  4
	.byte 0 @  5
	.byte 0 @  6
	.byte 0 @  7
	.byte 0 @  8
	.byte 0 @  9
	.byte 0 @ 10
	.byte 0 @ 11
	.byte 0 @ 12
	.byte 0 @ 13
	.byte 0 @ 14
	.byte 0 @ 15
	.byte 0 @ 16
	.byte 0 @ 17
	.byte 0 @ 18
	.byte 0 @ 19
	.byte 0 @ 20
	.byte 0 @ 21
	.byte 0 @ 22
	.byte 0 @ 23
	.byte 0 @ 24
	.byte 0 @ 25
	.byte 0 @ 26
	.byte 0 @ 27
	.byte 0 @ 28
	.byte 0 @ 29
	.byte 0 @ 30
	.byte 0 @ 31
	.byte 0 @ 32
	.byte 0 @ 33
	.byte 0 @ 34
	.byte 0 @ 35
	.byte 0 @ 36
	.byte 0 @ 37
	.byte 0 @ 38
	.byte 0 @ 39
	.byte 0 @ 40
	.byte 0 @ 41
	.byte 0 @ 42
	.byte 0 @ 43
	.byte 0 @ 44
	.byte 0 @ 45
	.byte 0 @ 46
	.byte 0 @ 47
	.byte 0 @ 48
	.byte 0 @ 49
	.byte 0 @ 50
	.byte 0 @ 51
	.byte 0 @ 52
	.byte 1 @ 53
	.byte 1 @ 54
	.byte 1 @ 55
	.byte 1 @ 56
	.byte 1 @ 57
	.byte 1 @ 58
	.byte 1 @ 59
	.byte 1 @ 60
	.byte 1 @ 61
	.byte 1 @ 62
	.byte 2 @ 63
	.byte 2 @ 64
	.byte 2 @ 65
	.byte 2 @ 66
	.byte 2 @ 67
	.byte 2 @ 68
	.byte 2 @ 69
	.byte 2 @ 70
	.byte 2 @ 71
	.byte 2 @ 72
	.byte 2 @ 73
	.byte 2 @ 74
	.byte 2 @ 75
	.byte 2 @ 76
	.byte 2 @ 77
	.byte 2 @ 78
	.byte 2 @ 79
	.byte 2 @ 80
	.byte 2 @ 81
	.byte 2 @ 82
	.byte 2 @ 83
	.byte 2 @ 84
	.byte 2 @ 85
	.byte 2 @ 86
	.byte 2 @ 87
	.byte 2 @ 88
	.byte 2 @ 89
	.byte 2 @ 90
	.byte 2 @ 91
	.byte 2 @ 92
	.byte 2 @ 93
	.byte 2 @ 94
	.byte 2 @ 95
	.byte 2 @ 96
	.byte 2 @ 97
	.byte 2 @ 98
	.byte 2 @ 99
	.byte 2 @ 100
	.byte 2 @ 101
	.byte 2 @ 102
	.byte 2 @ 103
	.byte 2 @ 104
	.byte 2 @ 105
	.byte 2 @ 106
	.byte 2 @ 107
	.byte 2 @ 108
	.byte 2 @ 109
	.byte 2 @ 110
	.byte 2 @ 111
	.byte 2 @ 112
	.byte 2 @ 113
	.byte 2 @ 114
	.byte 2 @ 115
	.byte 2 @ 116
	.byte 2 @ 117
	.byte 2 @ 118
	.byte 2 @ 119
	.byte 2 @ 120
	.byte 2 @ 121
	.byte 2 @ 122
	.byte 2 @ 123
	.byte 2 @ 124
	.byte 2 @ 125
	.byte 2 @ 126
	.byte 2 @ 127

.set dppt_KeySplitTable31, . - 0    @ | 31
	.byte 0 @  0
	.byte 0 @  1
	.byte 0 @  2
	.byte 0 @  3
	.byte 0 @  4
	.byte 0 @  5
	.byte 0 @  6
	.byte 0 @  7
	.byte 0 @  8
	.byte 0 @  9
	.byte 0 @ 10
	.byte 0 @ 11
	.byte 0 @ 12
	.byte 0 @ 13
	.byte 0 @ 14
	.byte 0 @ 15
	.byte 0 @ 16
	.byte 0 @ 17
	.byte 0 @ 18
	.byte 0 @ 19
	.byte 0 @ 20
	.byte 0 @ 21
	.byte 0 @ 22
	.byte 0 @ 23
	.byte 0 @ 24
	.byte 0 @ 25
	.byte 0 @ 26
	.byte 0 @ 27
	.byte 0 @ 28
	.byte 0 @ 29
	.byte 0 @ 30
	.byte 0 @ 31
	.byte 1 @ 32
	.byte 1 @ 33
	.byte 1 @ 34
	.byte 1 @ 35
	.byte 1 @ 36
	.byte 1 @ 37
	.byte 1 @ 38
	.byte 1 @ 39
	.byte 1 @ 40
	.byte 1 @ 41
	.byte 1 @ 42
	.byte 1 @ 43
	.byte 1 @ 44
	.byte 1 @ 45
	.byte 1 @ 46
	.byte 1 @ 47
	.byte 1 @ 48
	.byte 1 @ 49
	.byte 1 @ 50
	.byte 1 @ 51
	.byte 1 @ 52
	.byte 1 @ 53
	.byte 1 @ 54
	.byte 1 @ 55
	.byte 1 @ 56
	.byte 1 @ 57
	.byte 1 @ 58
	.byte 1 @ 59
	.byte 1 @ 60
	.byte 1 @ 61
	.byte 1 @ 62
	.byte 1 @ 63
	.byte 1 @ 64
	.byte 1 @ 65
	.byte 1 @ 66
	.byte 1 @ 67
	.byte 1 @ 68
	.byte 1 @ 69
	.byte 1 @ 70
	.byte 1 @ 71
	.byte 1 @ 72
	.byte 1 @ 73
	.byte 1 @ 74
	.byte 1 @ 75
	.byte 1 @ 76
	.byte 1 @ 77
	.byte 1 @ 78
	.byte 1 @ 79
	.byte 1 @ 80
	.byte 1 @ 81
	.byte 1 @ 82
	.byte 1 @ 83
	.byte 1 @ 84
	.byte 1 @ 85
	.byte 1 @ 86
	.byte 1 @ 87
	.byte 1 @ 88
	.byte 1 @ 89
	.byte 1 @ 90
	.byte 1 @ 91
	.byte 1 @ 92
	.byte 1 @ 93
	.byte 1 @ 94
	.byte 1 @ 95
	.byte 1 @ 96
	.byte 1 @ 97
	.byte 1 @ 98
	.byte 1 @ 99
	.byte 1 @ 100
	.byte 1 @ 101
	.byte 1 @ 102
	.byte 1 @ 103
	.byte 1 @ 104
	.byte 1 @ 105
	.byte 1 @ 106
	.byte 1 @ 107
	.byte 1 @ 108
	.byte 1 @ 109
	.byte 1 @ 110
	.byte 1 @ 111
	.byte 1 @ 112
	.byte 1 @ 113
	.byte 1 @ 114
	.byte 1 @ 115
	.byte 1 @ 116
	.byte 1 @ 117
	.byte 1 @ 118
	.byte 1 @ 119
	.byte 1 @ 120
	.byte 1 @ 121
	.byte 1 @ 122
	.byte 1 @ 123
	.byte 1 @ 124
	.byte 1 @ 125
	.byte 1 @ 126
	.byte 1 @ 127

.set dppt_KeySplitTable32, . - 0    @ | 47 | 60 | 72
	.byte 0 @  0
	.byte 0 @  1
	.byte 0 @  2
	.byte 0 @  3
	.byte 0 @  4
	.byte 0 @  5
	.byte 0 @  6
	.byte 0 @  7
	.byte 0 @  8
	.byte 0 @  9
	.byte 0 @ 10
	.byte 0 @ 11
	.byte 0 @ 12
	.byte 0 @ 13
	.byte 0 @ 14
	.byte 0 @ 15
	.byte 0 @ 16
	.byte 0 @ 17
	.byte 0 @ 18
	.byte 0 @ 19
	.byte 0 @ 20
	.byte 0 @ 21
	.byte 0 @ 22
	.byte 0 @ 23
	.byte 0 @ 24
	.byte 0 @ 25
	.byte 0 @ 26
	.byte 0 @ 27
	.byte 0 @ 28
	.byte 0 @ 29
	.byte 0 @ 30
	.byte 0 @ 31
	.byte 0 @ 32
	.byte 0 @ 33
	.byte 0 @ 34
	.byte 0 @ 35
	.byte 0 @ 36
	.byte 0 @ 37
	.byte 0 @ 38
	.byte 0 @ 39
	.byte 0 @ 40
	.byte 0 @ 41
	.byte 0 @ 42
	.byte 0 @ 43
	.byte 0 @ 44
	.byte 0 @ 45
	.byte 0 @ 46
	.byte 0 @ 47
	.byte 1 @ 48
	.byte 1 @ 49
	.byte 1 @ 50
	.byte 1 @ 51
	.byte 1 @ 52
	.byte 1 @ 53
	.byte 1 @ 54
	.byte 1 @ 55
	.byte 1 @ 56
	.byte 1 @ 57
	.byte 1 @ 58
	.byte 1 @ 59
	.byte 1 @ 60
	.byte 2 @ 61
	.byte 2 @ 62
	.byte 2 @ 63
	.byte 2 @ 64
	.byte 2 @ 65
	.byte 2 @ 66
	.byte 2 @ 67
	.byte 2 @ 68
	.byte 2 @ 69
	.byte 2 @ 70
	.byte 2 @ 71
	.byte 2 @ 72
	.byte 3 @ 73
	.byte 3 @ 74
	.byte 3 @ 75
	.byte 3 @ 76
	.byte 3 @ 77
	.byte 3 @ 78
	.byte 3 @ 79
	.byte 3 @ 80
	.byte 3 @ 81
	.byte 3 @ 82
	.byte 3 @ 83
	.byte 3 @ 84
	.byte 3 @ 85
	.byte 3 @ 86
	.byte 3 @ 87
	.byte 3 @ 88
	.byte 3 @ 89
	.byte 3 @ 90
	.byte 3 @ 91
	.byte 3 @ 92
	.byte 3 @ 93
	.byte 3 @ 94
	.byte 3 @ 95
	.byte 3 @ 96
	.byte 3 @ 97
	.byte 3 @ 98
	.byte 3 @ 99
	.byte 3 @ 100
	.byte 3 @ 101
	.byte 3 @ 102
	.byte 3 @ 103
	.byte 3 @ 104
	.byte 3 @ 105
	.byte 3 @ 106
	.byte 3 @ 107
	.byte 3 @ 108
	.byte 3 @ 109
	.byte 3 @ 110
	.byte 3 @ 111
	.byte 3 @ 112
	.byte 3 @ 113
	.byte 3 @ 114
	.byte 3 @ 115
	.byte 3 @ 116
	.byte 3 @ 117
	.byte 3 @ 118
	.byte 3 @ 119
	.byte 3 @ 120
	.byte 3 @ 121
	.byte 3 @ 122
	.byte 3 @ 123
	.byte 3 @ 124
	.byte 3 @ 125
	.byte 3 @ 126
	.byte 3 @ 127

.set dppt_KeySplitTable33, . - 0    @ | 72 | 89
	.byte 0 @  0
	.byte 0 @  1
	.byte 0 @  2
	.byte 0 @  3
	.byte 0 @  4
	.byte 0 @  5
	.byte 0 @  6
	.byte 0 @  7
	.byte 0 @  8
	.byte 0 @  9
	.byte 0 @ 10
	.byte 0 @ 11
	.byte 0 @ 12
	.byte 0 @ 13
	.byte 0 @ 14
	.byte 0 @ 15
	.byte 0 @ 16
	.byte 0 @ 17
	.byte 0 @ 18
	.byte 0 @ 19
	.byte 0 @ 20
	.byte 0 @ 21
	.byte 0 @ 22
	.byte 0 @ 23
	.byte 0 @ 24
	.byte 0 @ 25
	.byte 0 @ 26
	.byte 0 @ 27
	.byte 0 @ 28
	.byte 0 @ 29
	.byte 0 @ 30
	.byte 0 @ 31
	.byte 0 @ 32
	.byte 0 @ 33
	.byte 0 @ 34
	.byte 0 @ 35
	.byte 0 @ 36
	.byte 0 @ 37
	.byte 0 @ 38
	.byte 0 @ 39
	.byte 0 @ 40
	.byte 0 @ 41
	.byte 0 @ 42
	.byte 0 @ 43
	.byte 0 @ 44
	.byte 0 @ 45
	.byte 0 @ 46
	.byte 0 @ 47
	.byte 0 @ 48
	.byte 0 @ 49
	.byte 0 @ 50
	.byte 0 @ 51
	.byte 0 @ 52
	.byte 0 @ 53
	.byte 0 @ 54
	.byte 0 @ 55
	.byte 0 @ 56
	.byte 0 @ 57
	.byte 0 @ 58
	.byte 0 @ 59
	.byte 0 @ 60
	.byte 0 @ 61
	.byte 0 @ 62
	.byte 0 @ 63
	.byte 0 @ 64
	.byte 0 @ 65
	.byte 0 @ 66
	.byte 0 @ 67
	.byte 0 @ 68
	.byte 0 @ 69
	.byte 0 @ 70
	.byte 0 @ 71
	.byte 0 @ 72
	.byte 1 @ 73
	.byte 1 @ 74
	.byte 1 @ 75
	.byte 1 @ 76
	.byte 1 @ 77
	.byte 1 @ 78
	.byte 1 @ 79
	.byte 1 @ 80
	.byte 1 @ 81
	.byte 1 @ 82
	.byte 1 @ 83
	.byte 1 @ 84
	.byte 1 @ 85
	.byte 1 @ 86
	.byte 1 @ 87
	.byte 1 @ 88
	.byte 1 @ 89
	.byte 2 @ 90
	.byte 2 @ 91
	.byte 2 @ 92
	.byte 2 @ 93
	.byte 2 @ 94
	.byte 2 @ 95
	.byte 2 @ 96
	.byte 2 @ 97
	.byte 2 @ 98
	.byte 2 @ 99
	.byte 2 @ 100
	.byte 2 @ 101
	.byte 2 @ 102
	.byte 2 @ 103
	.byte 2 @ 104
	.byte 2 @ 105
	.byte 2 @ 106
	.byte 2 @ 107
	.byte 2 @ 108
	.byte 2 @ 109
	.byte 2 @ 110
	.byte 2 @ 111
	.byte 2 @ 112
	.byte 2 @ 113
	.byte 2 @ 114
	.byte 2 @ 115
	.byte 2 @ 116
	.byte 2 @ 117
	.byte 2 @ 118
	.byte 2 @ 119
	.byte 2 @ 120
	.byte 2 @ 121
	.byte 2 @ 122
	.byte 2 @ 123
	.byte 2 @ 124
	.byte 2 @ 125
	.byte 2 @ 126
	.byte 2 @ 127

.set dppt_KeySplitTable34, . - 0    @ | 57
	.byte 0 @  0
	.byte 0 @  1
	.byte 0 @  2
	.byte 0 @  3
	.byte 0 @  4
	.byte 0 @  5
	.byte 0 @  6
	.byte 0 @  7
	.byte 0 @  8
	.byte 0 @  9
	.byte 0 @ 10
	.byte 0 @ 11
	.byte 0 @ 12
	.byte 0 @ 13
	.byte 0 @ 14
	.byte 0 @ 15
	.byte 0 @ 16
	.byte 0 @ 17
	.byte 0 @ 18
	.byte 0 @ 19
	.byte 0 @ 20
	.byte 0 @ 21
	.byte 0 @ 22
	.byte 0 @ 23
	.byte 0 @ 24
	.byte 0 @ 25
	.byte 0 @ 26
	.byte 0 @ 27
	.byte 0 @ 28
	.byte 0 @ 29
	.byte 0 @ 30
	.byte 0 @ 31
	.byte 0 @ 32
	.byte 0 @ 33
	.byte 0 @ 34
	.byte 0 @ 35
	.byte 0 @ 36
	.byte 0 @ 37
	.byte 0 @ 38
	.byte 0 @ 39
	.byte 0 @ 40
	.byte 0 @ 41
	.byte 0 @ 42
	.byte 0 @ 43
	.byte 0 @ 44
	.byte 0 @ 45
	.byte 0 @ 46
	.byte 0 @ 47
	.byte 0 @ 48
	.byte 0 @ 49
	.byte 0 @ 50
	.byte 0 @ 51
	.byte 0 @ 52
	.byte 0 @ 53
	.byte 0 @ 54
	.byte 0 @ 55
	.byte 0 @ 56
	.byte 0 @ 57
	.byte 1 @ 58
	.byte 1 @ 59
	.byte 1 @ 60
	.byte 1 @ 61
	.byte 1 @ 62
	.byte 1 @ 63
	.byte 1 @ 64
	.byte 1 @ 65
	.byte 1 @ 66
	.byte 1 @ 67
	.byte 1 @ 68
	.byte 1 @ 69
	.byte 1 @ 70
	.byte 1 @ 71
	.byte 1 @ 72
	.byte 1 @ 73
	.byte 1 @ 74
	.byte 1 @ 75
	.byte 1 @ 76
	.byte 1 @ 77
	.byte 1 @ 78
	.byte 1 @ 79
	.byte 1 @ 80
	.byte 1 @ 81
	.byte 1 @ 82
	.byte 1 @ 83
	.byte 1 @ 84
	.byte 1 @ 85
	.byte 1 @ 86
	.byte 1 @ 87
	.byte 1 @ 88
	.byte 1 @ 89
	.byte 1 @ 90
	.byte 1 @ 91
	.byte 1 @ 92
	.byte 1 @ 93
	.byte 1 @ 94
	.byte 1 @ 95
	.byte 1 @ 96
	.byte 1 @ 97
	.byte 1 @ 98
	.byte 1 @ 99
	.byte 1 @ 100
	.byte 1 @ 101
	.byte 1 @ 102
	.byte 1 @ 103
	.byte 1 @ 104
	.byte 1 @ 105
	.byte 1 @ 106
	.byte 1 @ 107
	.byte 1 @ 108
	.byte 1 @ 109
	.byte 1 @ 110
	.byte 1 @ 111
	.byte 1 @ 112
	.byte 1 @ 113
	.byte 1 @ 114
	.byte 1 @ 115
	.byte 1 @ 116
	.byte 1 @ 117
	.byte 1 @ 118
	.byte 1 @ 119
	.byte 1 @ 120
	.byte 1 @ 121
	.byte 1 @ 122
	.byte 1 @ 123
	.byte 1 @ 124
	.byte 1 @ 125
	.byte 1 @ 126
	.byte 1 @ 127

.align 2
.global dppt_ProgrammableWaveData_sq25half
dppt_ProgrammableWaveData_sq25half:
	.byte 0xbb, 0xbb, 0x44, 0x44, 0x44, 0x44, 0x44, 0x44, 0xbb, 0xbb, 0x44, 0x44, 0x44, 0x44, 0x44, 0x44

.align 2
.global dppt_ProgrammableWaveData_sq50half
dppt_ProgrammableWaveData_sq50half:
	.byte 0xbb, 0xbb, 0xbb, 0xbb, 0x44, 0x44, 0x44, 0x44, 0xbb, 0xbb, 0xbb, 0xbb, 0x44, 0x44, 0x44, 0x44

.align 2
.global dppt_ProgrammableWaveData_sq50oct
dppt_ProgrammableWaveData_sq50oct:
	.byte 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00

.align 2
.global dppt_DirectSoundWaveData_dp_016bongo
dppt_DirectSoundWaveData_dp_016bongo:
	.word 0
	.word 13700096
	.word 0
	.word 3546
	.incbin "music_packs/DPPT/samples/dp_016bongo.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_053clap
dppt_DirectSoundWaveData_dp_053clap:
	.word 0
	.word 13700096
	.word 0
	.word 4542
	.incbin "music_packs/DPPT/samples/dp_053clap.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_060conga
dppt_DirectSoundWaveData_dp_060conga:
	.word 0
	.word 13700096
	.word 0
	.word 2254
	.incbin "music_packs/DPPT/samples/dp_060conga.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_062sleigh
dppt_DirectSoundWaveData_dp_062sleigh:
	.word 0
	.word 13700096
	.word 0
	.word 4227
	.incbin "music_packs/DPPT/samples/dp_062sleigh.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_093snare
dppt_DirectSoundWaveData_dp_093snare:
	.word 0
	.word 13700096
	.word 0
	.word 5615
	.incbin "music_packs/DPPT/samples/dp_093snare.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_808snare_16
dppt_DirectSoundWaveData_dp_808snare_16:
	.word 0
	.word 13700096
	.word 0
	.word 2839
	.incbin "music_packs/DPPT/samples/dp_808snare_16.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_accordion_c1_16
dppt_DirectSoundWaveData_dp_accordion_c1_16:
	.word 1073741824
	.word 54800384
	.word 2010
	.word 3445
	.incbin "music_packs/DPPT/samples/dp_accordion_c1_16.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_accordion_c2_16
dppt_DirectSoundWaveData_dp_accordion_c2_16:
	.word 1073741824
	.word 27400192
	.word 2128
	.word 3250
	.incbin "music_packs/DPPT/samples/dp_accordion_c2_16.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_accordion_c3_16
dppt_DirectSoundWaveData_dp_accordion_c3_16:
	.word 1073741824
	.word 13700096
	.word 1807
	.word 3411
	.incbin "music_packs/DPPT/samples/dp_accordion_c3_16.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_accordion_c4_16
dppt_DirectSoundWaveData_dp_accordion_c4_16:
	.word 1073741824
	.word 6850560
	.word 3115
	.word 5126
	.incbin "music_packs/DPPT/samples/dp_accordion_c4_16.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_acgt_e1_16
dppt_DirectSoundWaveData_dp_acgt_e1_16:
	.word 1073741824
	.word 43495424
	.word 1358
	.word 2535
	.incbin "music_packs/DPPT/samples/dp_acgt_e1_16.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_acgt_e2_16
dppt_DirectSoundWaveData_dp_acgt_e2_16:
	.word 1073741824
	.word 21747712
	.word 3036
	.word 5096
	.incbin "music_packs/DPPT/samples/dp_acgt_e2_16.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_acgt_e3_16
dppt_DirectSoundWaveData_dp_acgt_e3_16:
	.word 1073741824
	.word 10873856
	.word 2120
	.word 3519
	.incbin "music_packs/DPPT/samples/dp_acgt_e3_16.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_acgt_e4_16
dppt_DirectSoundWaveData_dp_acgt_e4_16:
	.word 1073741824
	.word 5436416
	.word 2117
	.word 3433
	.incbin "music_packs/DPPT/samples/dp_acgt_e4_16.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_africa_dr_16
dppt_DirectSoundWaveData_dp_africa_dr_16:
	.word 0
	.word 13700096
	.word 0
	.word 5992
	.incbin "music_packs/DPPT/samples/dp_africa_dr_16.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_altosax_c3_16
dppt_DirectSoundWaveData_dp_altosax_c3_16:
	.word 1073741824
	.word 13700096
	.word 4072
	.word 6218
	.incbin "music_packs/DPPT/samples/dp_altosax_c3_16.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_banjo48
dppt_DirectSoundWaveData_dp_banjo48:
	.word 1073741824
	.word 27400192
	.word 4685
	.word 6341
	.incbin "music_packs/DPPT/samples/dp_banjo48.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_banjo60
dppt_DirectSoundWaveData_dp_banjo60:
	.word 1073741824
	.word 13700096
	.word 3022
	.word 4472
	.incbin "music_packs/DPPT/samples/dp_banjo60.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_bass2
dppt_DirectSoundWaveData_dp_bass2:
	.word 0
	.word 13700096
	.word 0
	.word 4790
	.incbin "music_packs/DPPT/samples/dp_bass2.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_basschoir36
dppt_DirectSoundWaveData_dp_basschoir36:
	.word 1073741824
	.word 54800384
	.word 1244
	.word 4424
	.incbin "music_packs/DPPT/samples/dp_basschoir36.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_bassdr1
dppt_DirectSoundWaveData_dp_bassdr1:
	.word 0
	.word 13700096
	.word 0
	.word 2926
	.incbin "music_packs/DPPT/samples/dp_bassdr1.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_bassdr1_16
dppt_DirectSoundWaveData_dp_bassdr1_16:
	.word 0
	.word 13700096
	.word 0
	.word 3182
	.incbin "music_packs/DPPT/samples/dp_bassdr1_16.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_bassdr2_16
dppt_DirectSoundWaveData_dp_bassdr2_16:
	.word 0
	.word 13700096
	.word 0
	.word 3684
	.incbin "music_packs/DPPT/samples/dp_bassdr2_16.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_bluesgt_a2_16
dppt_DirectSoundWaveData_dp_bluesgt_a2_16:
	.word 1073741824
	.word 16291840
	.word 1660
	.word 2386
	.incbin "music_packs/DPPT/samples/dp_bluesgt_a2_16.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_cabassa_16
dppt_DirectSoundWaveData_dp_cabassa_16:
	.word 0
	.word 13700096
	.word 0
	.word 1709
	.incbin "music_packs/DPPT/samples/dp_cabassa_16.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_castanet_22
dppt_DirectSoundWaveData_dp_castanet_22:
	.word 0
	.word 13700096
	.word 0
	.word 1883
	.incbin "music_packs/DPPT/samples/dp_castanet_22.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_cawbell_16
dppt_DirectSoundWaveData_dp_cawbell_16:
	.word 0
	.word 13700096
	.word 0
	.word 1303
	.incbin "music_packs/DPPT/samples/dp_cawbell_16.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_china_cynbal
dppt_DirectSoundWaveData_dp_china_cynbal:
	.word 1073741824
	.word 13700096
	.word 4642
	.word 6638
	.incbin "music_packs/DPPT/samples/dp_china_cynbal.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_clavi_c1_16
dppt_DirectSoundWaveData_dp_clavi_c1_16:
	.word 1073741824
	.word 54800384
	.word 2717
	.word 5540
	.incbin "music_packs/DPPT/samples/dp_clavi_c1_16.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_clavi_c2_16
dppt_DirectSoundWaveData_dp_clavi_c2_16:
	.word 1073741824
	.word 27400192
	.word 2439
	.word 3875
	.incbin "music_packs/DPPT/samples/dp_clavi_c2_16.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_clavi_c3_16
dppt_DirectSoundWaveData_dp_clavi_c3_16:
	.word 1073741824
	.word 13700096
	.word 1510
	.word 2302
	.incbin "music_packs/DPPT/samples/dp_clavi_c3_16.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_clean_gt_c1_16
dppt_DirectSoundWaveData_dp_clean_gt_c1_16:
	.word 1073741824
	.word 54800384
	.word 2815
	.word 4251
	.incbin "music_packs/DPPT/samples/dp_clean_gt_c1_16.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_clean_gt_c2_16
dppt_DirectSoundWaveData_dp_clean_gt_c2_16:
	.word 1073741824
	.word 27400192
	.word 3597
	.word 5255
	.incbin "music_packs/DPPT/samples/dp_clean_gt_c2_16.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_clean_gt_c3_16
dppt_DirectSoundWaveData_dp_clean_gt_c3_16:
	.word 1073741824
	.word 13700096
	.word 1766
	.word 3567
	.incbin "music_packs/DPPT/samples/dp_clean_gt_c3_16.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_closed_hihat_16
dppt_DirectSoundWaveData_dp_closed_hihat_16:
	.word 0
	.word 13700096
	.word 0
	.word 2110
	.incbin "music_packs/DPPT/samples/dp_closed_hihat_16.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_closehight_16
dppt_DirectSoundWaveData_dp_closehight_16:
	.word 0
	.word 13700096
	.word 0
	.word 1759
	.incbin "music_packs/DPPT/samples/dp_closehight_16.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_cymbal1_16
dppt_DirectSoundWaveData_dp_cymbal1_16:
	.word 1073741824
	.word 13700096
	.word 4297
	.word 6648
	.incbin "music_packs/DPPT/samples/dp_cymbal1_16.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_dis_gt_c1_16
dppt_DirectSoundWaveData_dp_dis_gt_c1_16:
	.word 1073741824
	.word 54800384
	.word 942
	.word 2945
	.incbin "music_packs/DPPT/samples/dp_dis_gt_c1_16.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_dis_gt_c2_16
dppt_DirectSoundWaveData_dp_dis_gt_c2_16:
	.word 1073741824
	.word 27400192
	.word 2589
	.word 4423
	.incbin "music_packs/DPPT/samples/dp_dis_gt_c2_16.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_dis_gt_c3_16
dppt_DirectSoundWaveData_dp_dis_gt_c3_16:
	.word 1073741824
	.word 13700096
	.word 1475
	.word 2695
	.incbin "music_packs/DPPT/samples/dp_dis_gt_c3_16.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_dis_gt_c4_16
dppt_DirectSoundWaveData_dp_dis_gt_c4_16:
	.word 1073741824
	.word 6850560
	.word 2929
	.word 4292
	.incbin "music_packs/DPPT/samples/dp_dis_gt_c4_16.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_disgt_b4_16
dppt_DirectSoundWaveData_dp_disgt_b4_16:
	.word 1073741824
	.word 3629056
	.word 2092
	.word 3358
	.incbin "music_packs/DPPT/samples/dp_disgt_b4_16.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_disgt_c2_16
dppt_DirectSoundWaveData_dp_disgt_c2_16:
	.word 1073741824
	.word 27400192
	.word 8815
	.word 11151
	.incbin "music_packs/DPPT/samples/dp_disgt_c2_16.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_disgt_e1_16
dppt_DirectSoundWaveData_dp_disgt_e1_16:
	.word 1073741824
	.word 43495424
	.word 7684
	.word 10024
	.incbin "music_packs/DPPT/samples/dp_disgt_e1_16.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_disgt_e3_16
dppt_DirectSoundWaveData_dp_disgt_e3_16:
	.word 1073741824
	.word 10873856
	.word 2655
	.word 5078
	.incbin "music_packs/DPPT/samples/dp_disgt_e3_16.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_disgt_e4_16
dppt_DirectSoundWaveData_dp_disgt_e4_16:
	.word 1073741824
	.word 5436416
	.word 2655
	.word 5317
	.incbin "music_packs/DPPT/samples/dp_disgt_e4_16.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_dragon_dr_16
dppt_DirectSoundWaveData_dp_dragon_dr_16:
	.word 0
	.word 13700096
	.word 0
	.word 5480
	.incbin "music_packs/DPPT/samples/dp_dragon_dr_16.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_el_pia2_c3_22
dppt_DirectSoundWaveData_dp_el_pia2_c3_22:
	.word 1073741824
	.word 13700096
	.word 2186
	.word 4178
	.incbin "music_packs/DPPT/samples/dp_el_pia2_c3_22.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_el_pia2_c4_22
dppt_DirectSoundWaveData_dp_el_pia2_c4_22:
	.word 1073741824
	.word 6850560
	.word 4366
	.word 6770
	.incbin "music_packs/DPPT/samples/dp_el_pia2_c4_22.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_el_pia_c3_22
dppt_DirectSoundWaveData_dp_el_pia_c3_22:
	.word 1073741824
	.word 13700096
	.word 1574
	.word 3370
	.incbin "music_packs/DPPT/samples/dp_el_pia_c3_22.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_el_pia_c4_22
dppt_DirectSoundWaveData_dp_el_pia_c4_22:
	.word 1073741824
	.word 6850560
	.word 1900
	.word 2717
	.incbin "music_packs/DPPT/samples/dp_el_pia_c4_22.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_eternaguitar36
dppt_DirectSoundWaveData_dp_eternaguitar36:
	.word 1073741824
	.word 54800384
	.word 2374
	.word 4627
	.incbin "music_packs/DPPT/samples/dp_eternaguitar36.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_explosion
dppt_DirectSoundWaveData_dp_explosion:
	.word 1073741824
	.word 13700096
	.word 1602
	.word 2812
	.incbin "music_packs/DPPT/samples/dp_explosion.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_f_horn_c2_16
dppt_DirectSoundWaveData_dp_f_horn_c2_16:
	.word 1073741824
	.word 27400192
	.word 3716
	.word 5436
	.incbin "music_packs/DPPT/samples/dp_f_horn_c2_16.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_f_horn_c4_16
dppt_DirectSoundWaveData_dp_f_horn_c4_16:
	.word 1073741824
	.word 6850560
	.word 2830
	.word 6187
	.incbin "music_packs/DPPT/samples/dp_f_horn_c4_16.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_flute_c4_16
dppt_DirectSoundWaveData_dp_flute_c4_16:
	.word 1073741824
	.word 6850560
	.word 2955
	.word 4338
	.incbin "music_packs/DPPT/samples/dp_flute_c4_16.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_flute_c5_16
dppt_DirectSoundWaveData_dp_flute_c5_16:
	.word 1073741824
	.word 3425280
	.word 1745
	.word 3075
	.incbin "music_packs/DPPT/samples/dp_flute_c5_16.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_flute_c6_16
dppt_DirectSoundWaveData_dp_flute_c6_16:
	.word 1073741824
	.word 1712128
	.word 1063
	.word 2667
	.incbin "music_packs/DPPT/samples/dp_flute_c6_16.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_fretlessbass_d1_16
dppt_DirectSoundWaveData_dp_fretlessbass_d1_16:
	.word 1073741824
	.word 48821248
	.word 1858
	.word 3689
	.incbin "music_packs/DPPT/samples/dp_fretlessbass_d1_16.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_fretnoise60
dppt_DirectSoundWaveData_dp_fretnoise60:
	.word 0
	.word 13700096
	.word 0
	.word 3744
	.incbin "music_packs/DPPT/samples/dp_fretnoise60.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_glocken_c6_16
dppt_DirectSoundWaveData_dp_glocken_c6_16:
	.word 1073741824
	.word 1712128
	.word 1343
	.word 4024
	.incbin "music_packs/DPPT/samples/dp_glocken_c6_16.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_handclup1
dppt_DirectSoundWaveData_dp_handclup1:
	.word 0
	.word 13700096
	.word 0
	.word 2992
	.incbin "music_packs/DPPT/samples/dp_handclup1.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_harmonica_c3_16
dppt_DirectSoundWaveData_dp_harmonica_c3_16:
	.word 1073741824
	.word 13700096
	.word 1182
	.word 2818
	.incbin "music_packs/DPPT/samples/dp_harmonica_c3_16.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_harp_c3_16
dppt_DirectSoundWaveData_dp_harp_c3_16:
	.word 1073741824
	.word 13700096
	.word 1733
	.word 3594
	.incbin "music_packs/DPPT/samples/dp_harp_c3_16.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_harp_c4_16
dppt_DirectSoundWaveData_dp_harp_c4_16:
	.word 1073741824
	.word 6850560
	.word 2134
	.word 3675
	.incbin "music_packs/DPPT/samples/dp_harp_c4_16.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_harp_c5_16
dppt_DirectSoundWaveData_dp_harp_c5_16:
	.word 1073741824
	.word 3425280
	.word 1173
	.word 2300
	.incbin "music_packs/DPPT/samples/dp_harp_c5_16.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_harp_c6_16
dppt_DirectSoundWaveData_dp_harp_c6_16:
	.word 1073741824
	.word 1712128
	.word 1116
	.word 2304
	.incbin "music_packs/DPPT/samples/dp_harp_c6_16.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_india_per_16
dppt_DirectSoundWaveData_dp_india_per_16:
	.word 0
	.word 13700096
	.word 0
	.word 4572
	.incbin "music_packs/DPPT/samples/dp_india_per_16.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_kaaroop_16
dppt_DirectSoundWaveData_dp_kaaroop_16:
	.word 1073741824
	.word 13700096
	.word 808
	.word 2015
	.incbin "music_packs/DPPT/samples/dp_kaaroop_16.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_marin_c3_16
dppt_DirectSoundWaveData_dp_marin_c3_16:
	.word 1073741824
	.word 13700096
	.word 3305
	.word 5478
	.incbin "music_packs/DPPT/samples/dp_marin_c3_16.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_marin_c4_16
dppt_DirectSoundWaveData_dp_marin_c4_16:
	.word 1073741824
	.word 6850560
	.word 2483
	.word 4018
	.incbin "music_packs/DPPT/samples/dp_marin_c4_16.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_marin_c5_16
dppt_DirectSoundWaveData_dp_marin_c5_16:
	.word 1073741824
	.word 3425280
	.word 1554
	.word 2438
	.incbin "music_packs/DPPT/samples/dp_marin_c5_16.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_merotim_c2_16
dppt_DirectSoundWaveData_dp_merotim_c2_16:
	.word 1073741824
	.word 27400192
	.word 1874
	.word 2927
	.incbin "music_packs/DPPT/samples/dp_merotim_c2_16.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_merotim_c3_16
dppt_DirectSoundWaveData_dp_merotim_c3_16:
	.word 1073741824
	.word 13700096
	.word 2671
	.word 4547
	.incbin "music_packs/DPPT/samples/dp_merotim_c3_16.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_mute_conga_16
dppt_DirectSoundWaveData_dp_mute_conga_16:
	.word 0
	.word 13700096
	.word 0
	.word 1360
	.incbin "music_packs/DPPT/samples/dp_mute_conga_16.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_oboe_c3_16
dppt_DirectSoundWaveData_dp_oboe_c3_16:
	.word 1073741824
	.word 13700096
	.word 3618
	.word 6374
	.incbin "music_packs/DPPT/samples/dp_oboe_c3_16.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_oct_g3_16
dppt_DirectSoundWaveData_dp_oct_g3_16:
	.word 1073741824
	.word 9143296
	.word 1609
	.word 4159
	.incbin "music_packs/DPPT/samples/dp_oct_g3_16.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_oct_snare_16
dppt_DirectSoundWaveData_dp_oct_snare_16:
	.word 0
	.word 13700096
	.word 0
	.word 2472
	.incbin "music_packs/DPPT/samples/dp_oct_snare_16.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_octhit_c2_16
dppt_DirectSoundWaveData_dp_octhit_c2_16:
	.word 1073741824
	.word 27400192
	.word 4021
	.word 5980
	.incbin "music_packs/DPPT/samples/dp_octhit_c2_16.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_octlow_cs2_16
dppt_DirectSoundWaveData_dp_octlow_cs2_16:
	.word 1073741824
	.word 12931072
	.word 1310
	.word 2273
	.incbin "music_packs/DPPT/samples/dp_octlow_cs2_16.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_octlowbra_b2_16
dppt_DirectSoundWaveData_dp_octlowbra_b2_16:
	.word 1073741824
	.word 14515200
	.word 2382
	.word 4327
	.incbin "music_packs/DPPT/samples/dp_octlowbra_b2_16.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_open_hihat_16
dppt_DirectSoundWaveData_dp_open_hihat_16:
	.word 1073741824
	.word 13700096
	.word 3932
	.word 6118
	.incbin "music_packs/DPPT/samples/dp_open_hihat_16.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_openhight
dppt_DirectSoundWaveData_dp_openhight:
	.word 1073741824
	.word 13700096
	.word 1688
	.word 5069
	.incbin "music_packs/DPPT/samples/dp_openhight.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_orchhitmajor60
dppt_DirectSoundWaveData_dp_orchhitmajor60:
	.word 0
	.word 13700096
	.word 0
	.word 12746
	.incbin "music_packs/DPPT/samples/dp_orchhitmajor60.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_orchhitminor60
dppt_DirectSoundWaveData_dp_orchhitminor60:
	.word 0
	.word 13700096
	.word 0
	.word 12701
	.incbin "music_packs/DPPT/samples/dp_orchhitminor60.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_org1_c2_16
dppt_DirectSoundWaveData_dp_org1_c2_16:
	.word 1073741824
	.word 27400192
	.word 1452
	.word 5552
	.incbin "music_packs/DPPT/samples/dp_org1_c2_16.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_org1_c3_16
dppt_DirectSoundWaveData_dp_org1_c3_16:
	.word 1073741824
	.word 13700096
	.word 4157
	.word 9436
	.incbin "music_packs/DPPT/samples/dp_org1_c3_16.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_org1_c4_16
dppt_DirectSoundWaveData_dp_org1_c4_16:
	.word 1073741824
	.word 6850560
	.word 3439
	.word 5843
	.incbin "music_packs/DPPT/samples/dp_org1_c4_16.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_org1_c5_16
dppt_DirectSoundWaveData_dp_org1_c5_16:
	.word 1073741824
	.word 3425280
	.word 1429
	.word 3653
	.incbin "music_packs/DPPT/samples/dp_org1_c5_16.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_org4_c3_16
dppt_DirectSoundWaveData_dp_org4_c3_16:
	.word 1073741824
	.word 13700096
	.word 1778
	.word 5354
	.incbin "music_packs/DPPT/samples/dp_org4_c3_16.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_org4_c4_16
dppt_DirectSoundWaveData_dp_org4_c4_16:
	.word 1073741824
	.word 6850560
	.word 2932
	.word 5076
	.incbin "music_packs/DPPT/samples/dp_org4_c4_16.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_org5_c3_16
dppt_DirectSoundWaveData_dp_org5_c3_16:
	.word 1073741824
	.word 13700096
	.word 2047
	.word 4294
	.incbin "music_packs/DPPT/samples/dp_org5_c3_16.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_pedalhight
dppt_DirectSoundWaveData_dp_pedalhight:
	.word 0
	.word 13700096
	.word 0
	.word 1324
	.incbin "music_packs/DPPT/samples/dp_pedalhight.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_pic_g4_16
dppt_DirectSoundWaveData_dp_pic_g4_16:
	.word 1073741824
	.word 9143296
	.word 983
	.word 2272
	.incbin "music_packs/DPPT/samples/dp_pic_g4_16.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_pic_g5_16
dppt_DirectSoundWaveData_dp_pic_g5_16:
	.word 1073741824
	.word 4572160
	.word 1271
	.word 2267
	.incbin "music_packs/DPPT/samples/dp_pic_g5_16.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_pickbass_e1_16
dppt_DirectSoundWaveData_dp_pickbass_e1_16:
	.word 1073741824
	.word 86989824
	.word 4591
	.word 7604
	.incbin "music_packs/DPPT/samples/dp_pickbass_e1_16.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_power_gt_b1_16
dppt_DirectSoundWaveData_dp_power_gt_b1_16:
	.word 1073741824
	.word 29029376
	.word 4724
	.word 6855
	.incbin "music_packs/DPPT/samples/dp_power_gt_b1_16.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_power_gt_e1_16
dppt_DirectSoundWaveData_dp_power_gt_e1_16:
	.word 1073741824
	.word 43495424
	.word 6889
	.word 10105
	.incbin "music_packs/DPPT/samples/dp_power_gt_e1_16.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_power_gt_e2_16
dppt_DirectSoundWaveData_dp_power_gt_e2_16:
	.word 1073741824
	.word 21747712
	.word 2621
	.word 5160
	.incbin "music_packs/DPPT/samples/dp_power_gt_e2_16.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_reverscyn_16
dppt_DirectSoundWaveData_dp_reverscyn_16:
	.word 1073741824
	.word 27400192
	.word 788
	.word 3243
	.incbin "music_packs/DPPT/samples/dp_reverscyn_16.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_ridecap
dppt_DirectSoundWaveData_dp_ridecap:
	.word 0
	.word 13700096
	.word 0
	.word 4665
	.incbin "music_packs/DPPT/samples/dp_ridecap.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_ridecynbal
dppt_DirectSoundWaveData_dp_ridecynbal:
	.word 1073741824
	.word 13700096
	.word 537
	.word 1610
	.incbin "music_packs/DPPT/samples/dp_ridecynbal.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_rim1_roop
dppt_DirectSoundWaveData_dp_rim1_roop:
	.word 1073741824
	.word 13700096
	.word 1737
	.word 2780
	.incbin "music_packs/DPPT/samples/dp_rim1_roop.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_sawtoothlead60
dppt_DirectSoundWaveData_dp_sawtoothlead60:
	.word 1073741824
	.word 13700096
	.word 3130
	.word 10646
	.incbin "music_packs/DPPT/samples/dp_sawtoothlead60.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_sheiker
dppt_DirectSoundWaveData_dp_sheiker:
	.word 0
	.word 13700096
	.word 0
	.word 2109
	.incbin "music_packs/DPPT/samples/dp_sheiker.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_slapbass_c1_16
dppt_DirectSoundWaveData_dp_slapbass_c1_16:
	.word 1073741824
	.word 54800384
	.word 3717
	.word 5772
	.incbin "music_packs/DPPT/samples/dp_slapbass_c1_16.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_slapbass_g1_16
dppt_DirectSoundWaveData_dp_slapbass_g1_16:
	.word 1073741824
	.word 73149440
	.word 2142
	.word 4323
	.incbin "music_packs/DPPT/samples/dp_slapbass_g1_16.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_sne1_roop
dppt_DirectSoundWaveData_dp_sne1_roop:
	.word 0
	.word 13700096
	.word 0
	.word 2621
	.incbin "music_packs/DPPT/samples/dp_sne1_roop.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_sne2_loop
dppt_DirectSoundWaveData_dp_sne2_loop:
	.word 0
	.word 13700096
	.word 0
	.word 2007
	.incbin "music_packs/DPPT/samples/dp_sne2_loop.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_sopranochoir60
dppt_DirectSoundWaveData_dp_sopranochoir60:
	.word 1073741824
	.word 13700096
	.word 1705
	.word 6565
	.incbin "music_packs/DPPT/samples/dp_sopranochoir60.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_spearpillarwind60
dppt_DirectSoundWaveData_dp_spearpillarwind60:
	.word 1073741824
	.word 13700096
	.word 1720
	.word 14411
	.incbin "music_packs/DPPT/samples/dp_spearpillarwind60.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_sting_bass_e1_16
dppt_DirectSoundWaveData_dp_sting_bass_e1_16:
	.word 1073741824
	.word 86989824
	.word 4219
	.word 8417
	.incbin "music_packs/DPPT/samples/dp_sting_bass_e1_16.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_strings_c1_16
dppt_DirectSoundWaveData_dp_strings_c1_16:
	.word 1073741824
	.word 54800384
	.word 2868
	.word 6129
	.incbin "music_packs/DPPT/samples/dp_strings_c1_16.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_strings_c2_16
dppt_DirectSoundWaveData_dp_strings_c2_16:
	.word 1073741824
	.word 27400192
	.word 2295
	.word 5572
	.incbin "music_packs/DPPT/samples/dp_strings_c2_16.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_strings_c3_16
dppt_DirectSoundWaveData_dp_strings_c3_16:
	.word 1073741824
	.word 13700096
	.word 4466
	.word 7101
	.incbin "music_packs/DPPT/samples/dp_strings_c3_16.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_strings_c4_16
dppt_DirectSoundWaveData_dp_strings_c4_16:
	.word 1073741824
	.word 6850560
	.word 2811
	.word 6780
	.incbin "music_packs/DPPT/samples/dp_strings_c4_16.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_sty_piano_c0_16
dppt_DirectSoundWaveData_dp_sty_piano_c0_16:
	.word 1073741824
	.word 109600768
	.word 4336
	.word 6579
	.incbin "music_packs/DPPT/samples/dp_sty_piano_c0_16.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_sty_piano_c1_16
dppt_DirectSoundWaveData_dp_sty_piano_c1_16:
	.word 1073741824
	.word 54800384
	.word 3967
	.word 5598
	.incbin "music_packs/DPPT/samples/dp_sty_piano_c1_16.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_sty_piano_c2_16
dppt_DirectSoundWaveData_dp_sty_piano_c2_16:
	.word 1073741824
	.word 27400192
	.word 6528
	.word 9083
	.incbin "music_packs/DPPT/samples/dp_sty_piano_c2_16.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_sty_piano_c3_16
dppt_DirectSoundWaveData_dp_sty_piano_c3_16:
	.word 1073741824
	.word 13700096
	.word 4559
	.word 8035
	.incbin "music_packs/DPPT/samples/dp_sty_piano_c3_16.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_sty_piano_c4_16
dppt_DirectSoundWaveData_dp_sty_piano_c4_16:
	.word 1073741824
	.word 6850560
	.word 2318
	.word 5357
	.incbin "music_packs/DPPT/samples/dp_sty_piano_c4_16.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_sty_piano_c5_16
dppt_DirectSoundWaveData_dp_sty_piano_c5_16:
	.word 1073741824
	.word 3425280
	.word 3110
	.word 5175
	.incbin "music_packs/DPPT/samples/dp_sty_piano_c5_16.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_sty_piano_c6_16
dppt_DirectSoundWaveData_dp_sty_piano_c6_16:
	.word 1073741824
	.word 1712128
	.word 2640
	.word 4303
	.incbin "music_packs/DPPT/samples/dp_sty_piano_c6_16.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_sty_piano_f4_16
dppt_DirectSoundWaveData_dp_sty_piano_f4_16:
	.word 1073741824
	.word 5131264
	.word 1847
	.word 3625
	.incbin "music_packs/DPPT/samples/dp_sty_piano_f4_16.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_sty_piano_g1_16
dppt_DirectSoundWaveData_dp_sty_piano_g1_16:
	.word 1073741824
	.word 36575232
	.word 4012
	.word 5910
	.incbin "music_packs/DPPT/samples/dp_sty_piano_g1_16.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_sty_piano_g3_16
dppt_DirectSoundWaveData_dp_sty_piano_g3_16:
	.word 1073741824
	.word 9143296
	.word 4074
	.word 6571
	.incbin "music_packs/DPPT/samples/dp_sty_piano_g3_16.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_sy_clarinet_c3_16
dppt_DirectSoundWaveData_dp_sy_clarinet_c3_16:
	.word 1073741824
	.word 13700096
	.word 4672
	.word 7228
	.incbin "music_packs/DPPT/samples/dp_sy_clarinet_c3_16.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_synbass1_c2_16
dppt_DirectSoundWaveData_dp_synbass1_c2_16:
	.word 1073741824
	.word 54800384
	.word 399
	.word 804
	.incbin "music_packs/DPPT/samples/dp_synbass1_c2_16.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_synbass2_c1_16
dppt_DirectSoundWaveData_dp_synbass2_c1_16:
	.word 1073741824
	.word 54800384
	.word 2126
	.word 4766
	.incbin "music_packs/DPPT/samples/dp_synbass2_c1_16.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_synbass_c1_16
dppt_DirectSoundWaveData_dp_synbass_c1_16:
	.word 1073741824
	.word 54800384
	.word 2251
	.word 3686
	.incbin "music_packs/DPPT/samples/dp_synbass_c1_16.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_synthkick
dppt_DirectSoundWaveData_dp_synthkick:
	.word 0
	.word 13700096
	.word 0
	.word 2030
	.incbin "music_packs/DPPT/samples/dp_synthkick.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_synthsnare
dppt_DirectSoundWaveData_dp_synthsnare:
	.word 0
	.word 13700096
	.word 0
	.word 3257
	.incbin "music_packs/DPPT/samples/dp_synthsnare.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_tambourine_16
dppt_DirectSoundWaveData_dp_tambourine_16:
	.word 0
	.word 13700096
	.word 0
	.word 3006
	.incbin "music_packs/DPPT/samples/dp_tambourine_16.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_tenorchoir48
dppt_DirectSoundWaveData_dp_tenorchoir48:
	.word 1073741824
	.word 27400192
	.word 1331
	.word 5697
	.incbin "music_packs/DPPT/samples/dp_tenorchoir48.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_timpany_as_16
dppt_DirectSoundWaveData_dp_timpany_as_16:
	.word 1073741824
	.word 30755840
	.word 2187
	.word 4152
	.incbin "music_packs/DPPT/samples/dp_timpany_as_16.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_timpany_e_16
dppt_DirectSoundWaveData_dp_timpany_e_16:
	.word 1073741824
	.word 41054208
	.word 3579
	.word 6516
	.incbin "music_packs/DPPT/samples/dp_timpany_e_16.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_tom1_16
dppt_DirectSoundWaveData_dp_tom1_16:
	.word 0
	.word 41054208
	.word 0
	.word 4378
	.incbin "music_packs/DPPT/samples/dp_tom1_16.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_tom_16
dppt_DirectSoundWaveData_dp_tom_16:
	.word 0
	.word 13700096
	.word 0
	.word 3918
	.incbin "music_packs/DPPT/samples/dp_tom_16.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_tp_b4_16
dppt_DirectSoundWaveData_dp_tp_b4_16:
	.word 1073741824
	.word 3629056
	.word 1262
	.word 3479
	.incbin "music_packs/DPPT/samples/dp_tp_b4_16.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_tp_cs3_16
dppt_DirectSoundWaveData_dp_tp_cs3_16:
	.word 1073741824
	.word 12931072
	.word 2335
	.word 4395
	.incbin "music_packs/DPPT/samples/dp_tp_cs3_16.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_tp_cs4_16
dppt_DirectSoundWaveData_dp_tp_cs4_16:
	.word 1073741824
	.word 6465536
	.word 1969
	.word 4045
	.incbin "music_packs/DPPT/samples/dp_tp_cs4_16.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_triangle_16
dppt_DirectSoundWaveData_dp_triangle_16:
	.word 1073741824
	.word 13700096
	.word 2116
	.word 3054
	.incbin "music_packs/DPPT/samples/dp_triangle_16.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_trinitypiano36
dppt_DirectSoundWaveData_dp_trinitypiano36:
	.word 1073741824
	.word 54800384
	.word 2092
	.word 3317
	.incbin "music_packs/DPPT/samples/dp_trinitypiano36.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_trinitypiano48
dppt_DirectSoundWaveData_dp_trinitypiano48:
	.word 1073741824
	.word 27400192
	.word 2763
	.word 4197
	.incbin "music_packs/DPPT/samples/dp_trinitypiano48.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_trinitypiano60
dppt_DirectSoundWaveData_dp_trinitypiano60:
	.word 1073741824
	.word 13700096
	.word 2673
	.word 4209
	.incbin "music_packs/DPPT/samples/dp_trinitypiano60.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_trinitypiano72
dppt_DirectSoundWaveData_dp_trinitypiano72:
	.word 1073741824
	.word 6849536
	.word 1603
	.word 2626
	.incbin "music_packs/DPPT/samples/dp_trinitypiano72.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_trombone_c2_16
dppt_DirectSoundWaveData_dp_trombone_c2_16:
	.word 1073741824
	.word 27400192
	.word 1723
	.word 3071
	.incbin "music_packs/DPPT/samples/dp_trombone_c2_16.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_trombone_c3_16
dppt_DirectSoundWaveData_dp_trombone_c3_16:
	.word 1073741824
	.word 13700096
	.word 2100
	.word 3543
	.incbin "music_packs/DPPT/samples/dp_trombone_c3_16.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_trombone_c4_16
dppt_DirectSoundWaveData_dp_trombone_c4_16:
	.word 1073741824
	.word 6850560
	.word 1613
	.word 2965
	.incbin "music_packs/DPPT/samples/dp_trombone_c4_16.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_tub_bell_c3_16
dppt_DirectSoundWaveData_dp_tub_bell_c3_16:
	.word 1073741824
	.word 27400192
	.word 2906
	.word 5330
	.incbin "music_packs/DPPT/samples/dp_tub_bell_c3_16.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_tub_bell_c4_16
dppt_DirectSoundWaveData_dp_tub_bell_c4_16:
	.word 1073741824
	.word 13700096
	.word 1666
	.word 4261
	.incbin "music_packs/DPPT/samples/dp_tub_bell_c4_16.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_tub_bell_c5_16
dppt_DirectSoundWaveData_dp_tub_bell_c5_16:
	.word 1073741824
	.word 6850560
	.word 2791
	.word 5555
	.incbin "music_packs/DPPT/samples/dp_tub_bell_c5_16.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_tub_bell_c6_16
dppt_DirectSoundWaveData_dp_tub_bell_c6_16:
	.word 1073741824
	.word 3425280
	.word 2599
	.word 5761
	.incbin "music_packs/DPPT/samples/dp_tub_bell_c6_16.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_tuba_c1_22
dppt_DirectSoundWaveData_dp_tuba_c1_22:
	.word 1073741824
	.word 54800384
	.word 2287
	.word 4039
	.incbin "music_packs/DPPT/samples/dp_tuba_c1_22.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_tuba_c2_22
dppt_DirectSoundWaveData_dp_tuba_c2_22:
	.word 1073741824
	.word 27400192
	.word 1179
	.word 2629
	.incbin "music_packs/DPPT/samples/dp_tuba_c2_22.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_vibra_c1_16
dppt_DirectSoundWaveData_dp_vibra_c1_16:
	.word 1073741824
	.word 54800384
	.word 4533
	.word 6175
	.incbin "music_packs/DPPT/samples/dp_vibra_c1_16.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_vibra_c2_16
dppt_DirectSoundWaveData_dp_vibra_c2_16:
	.word 1073741824
	.word 27400192
	.word 4048
	.word 5482
	.incbin "music_packs/DPPT/samples/dp_vibra_c2_16.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_vibra_c3_16
dppt_DirectSoundWaveData_dp_vibra_c3_16:
	.word 1073741824
	.word 13700096
	.word 3043
	.word 5165
	.incbin "music_packs/DPPT/samples/dp_vibra_c3_16.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_vibra_c4_16
dppt_DirectSoundWaveData_dp_vibra_c4_16:
	.word 1073741824
	.word 6850560
	.word 2358
	.word 4401
	.incbin "music_packs/DPPT/samples/dp_vibra_c4_16.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_vibra_c5_16
dppt_DirectSoundWaveData_dp_vibra_c5_16:
	.word 1073741824
	.word 3425280
	.word 2882
	.word 4676
	.incbin "music_packs/DPPT/samples/dp_vibra_c5_16.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_vibra_c6_16
dppt_DirectSoundWaveData_dp_vibra_c6_16:
	.word 1073741824
	.word 1712128
	.word 2928
	.word 4696
	.incbin "music_packs/DPPT/samples/dp_vibra_c6_16.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_violin_c1_16
dppt_DirectSoundWaveData_dp_violin_c1_16:
	.word 1073741824
	.word 54800384
	.word 4285
	.word 6120
	.incbin "music_packs/DPPT/samples/dp_violin_c1_16.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_violin_c3_16
dppt_DirectSoundWaveData_dp_violin_c3_16:
	.word 1073741824
	.word 13700096
	.word 2059
	.word 4010
	.incbin "music_packs/DPPT/samples/dp_violin_c3_16.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_violin_c4_16
dppt_DirectSoundWaveData_dp_violin_c4_16:
	.word 1073741824
	.word 6850560
	.word 2910
	.word 6087
	.incbin "music_packs/DPPT/samples/dp_violin_c4_16.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_violin_c5_16
dppt_DirectSoundWaveData_dp_violin_c5_16:
	.word 1073741824
	.word 3425280
	.word 2077
	.word 5972
	.incbin "music_packs/DPPT/samples/dp_violin_c5_16.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_whistle_c5_16
dppt_DirectSoundWaveData_dp_whistle_c5_16:
	.word 1073741824
	.word 3425280
	.word 1456
	.word 5558
	.incbin "music_packs/DPPT/samples/dp_whistle_c5_16.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_woodbass_d3_16
dppt_DirectSoundWaveData_dp_woodbass_d3_16:
	.word 1073741824
	.word 24411136
	.word 1474
	.word 2480
	.incbin "music_packs/DPPT/samples/dp_woodbass_d3_16.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_woodbass_g1_16
dppt_DirectSoundWaveData_dp_woodbass_g1_16:
	.word 1073741824
	.word 73149440
	.word 2781
	.word 4681
	.incbin "music_packs/DPPT/samples/dp_woodbass_g1_16.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_woodbass_gs2_16
dppt_DirectSoundWaveData_dp_woodbass_gs2_16:
	.word 1073741824
	.word 34522112
	.word 1572
	.word 3791
	.incbin "music_packs/DPPT/samples/dp_woodbass_gs2_16.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_woodblock_16
dppt_DirectSoundWaveData_dp_woodblock_16:
	.word 0
	.word 13700096
	.word 0
	.word 1849
	.incbin "music_packs/DPPT/samples/dp_woodblock_16.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_woodpat_c4_16
dppt_DirectSoundWaveData_dp_woodpat_c4_16:
	.word 1073741824
	.word 3425280
	.word 280
	.word 1290
	.incbin "music_packs/DPPT/samples/dp_woodpat_c4_16.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_xylphone_c2_16
dppt_DirectSoundWaveData_dp_xylphone_c2_16:
	.word 1073741824
	.word 27400192
	.word 1161
	.word 2961
	.incbin "music_packs/DPPT/samples/dp_xylphone_c2_16.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_xylphone_c3_16
dppt_DirectSoundWaveData_dp_xylphone_c3_16:
	.word 1073741824
	.word 13700096
	.word 832
	.word 1810
	.incbin "music_packs/DPPT/samples/dp_xylphone_c3_16.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_xylphone_c4_16
dppt_DirectSoundWaveData_dp_xylphone_c4_16:
	.word 1073741824
	.word 6850560
	.word 1345
	.word 2762
	.incbin "music_packs/DPPT/samples/dp_xylphone_c4_16.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_xylphone_c5_16
dppt_DirectSoundWaveData_dp_xylphone_c5_16:
	.word 1073741824
	.word 3425280
	.word 1632
	.word 2963
	.incbin "music_packs/DPPT/samples/dp_xylphone_c5_16.pcm"

.align 2
.global dppt_DirectSoundWaveData_dp_xylphone_c6_16
dppt_DirectSoundWaveData_dp_xylphone_c6_16:
	.word 1073741824
	.word 1712128
	.word 1769
	.word 2725
	.incbin "music_packs/DPPT/samples/dp_xylphone_c6_16.pcm"

.align 2
.global dppt_DirectSoundWaveData_pl_musicbox62
dppt_DirectSoundWaveData_pl_musicbox62:
	.word 1073741824
	.word 12205056
	.word 1712
	.word 2940
	.incbin "music_packs/DPPT/samples/pl_musicbox62.pcm"

.align 2
.global dppt_DirectSoundWaveData_pl_musicbox79
dppt_DirectSoundWaveData_pl_musicbox79:
	.word 1073741824
	.word 4572160
	.word 1498
	.word 2726
	.incbin "music_packs/DPPT/samples/pl_musicbox79.pcm"

.align 2
.global dppt_DirectSoundWaveData_sc88pro_bubbles
dppt_DirectSoundWaveData_sc88pro_bubbles:
	.word 0
	.word 13700096
	.word 0
	.word 4095
	.incbin "music_packs/DPPT/samples/sc88pro_bubbles.pcm"

.align 2
.global dppt_DirectSoundWaveData_sc88pro_square_wave
dppt_DirectSoundWaveData_sc88pro_square_wave:
	.word 1073741824
	.word 6850048
	.word 3249
	.word 7171
	.incbin "music_packs/DPPT/samples/sc88pro_square_wave.pcm"

.align 2
.global dppt_DirectSoundWaveData_sc88pro_wind
dppt_DirectSoundWaveData_sc88pro_wind:
	.word 1073741824
	.word 13700096
	.word 2246
	.word 4657
	.incbin "music_packs/DPPT/samples/sc88pro_wind.pcm"

.align 2
.global dppt_DirectSoundWaveData_trinity_cymbal_crash
dppt_DirectSoundWaveData_trinity_cymbal_crash:
	.word 1073741824
	.word 11289600
	.word 1576
	.word 2257
	.incbin "music_packs/DPPT/samples/trinity_cymbal_crash.pcm"

	.align 2
.global dppt_voicegroup191
dppt_voicegroup191: @ DPPt main
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_reverscyn_16, 255, 0, 255, 0
	voice_keysplit_all dppt_voicegroup192				 @ drums 1
	voice_keysplit dppt_voicegroup195, dppt_KeySplitTable6     @ piano
	voice_keysplit dppt_voicegroup196, dppt_KeySplitTable7     @ piano low
	voice_keysplit dppt_voicegroup197, dppt_KeySplitTable8     @ ep 1
	voice_keysplit dppt_voicegroup198, dppt_KeySplitTable9     @ ep 2
	voice_keysplit_all dppt_voicegroup193				 @ drums 2
	voice_keysplit dppt_voicegroup199, dppt_KeySplitTable10    @ clavi
	voice_noise_alt 60, 0, 0, 1, 0, 3, 1
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_glocken_c6_16, 255, 247, 0, 208
	voice_square_1_alt 60, 0, 0, 1, 1, 2, 6, 2         @ double up of 070
	voice_keysplit dppt_voicegroup200, dppt_KeySplitTable11    @ vibraphone
	voice_keysplit dppt_voicegroup201, dppt_KeySplitTable12    @ marimba
	voice_keysplit dppt_voicegroup202, dppt_KeySplitTable13    @ xylophone
	voice_keysplit dppt_voicegroup203, dppt_KeySplitTable14    @ tubular bell
	voice_keysplit dppt_voicegroup204, dppt_KeySplitTable15    @ trinity piano
	voice_keysplit_all dppt_voicegroup194				 @ synth kick + snare
	voice_keysplit dppt_voicegroup205, dppt_KeySplitTable16    @ rotary organ
	voice_keysplit dppt_voicegroup206, dppt_KeySplitTable17    @ straight organ
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_org5_c3_16, 255, 175, 235, 171
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_sawtoothlead60, 255, 200, 255, 171
	voice_keysplit dppt_voicegroup207, dppt_KeySplitTable18    @ accordion
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_harmonica_c3_16, 67, 247, 191, 171
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_fretnoise60, 255, 0, 255, 0
	voice_keysplit dppt_voicegroup208, dppt_KeySplitTable19    @ acoustic guitar
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_bluesgt_a2_16, 255, 255, 227, 208
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_eternaguitar36, 255, 253, 159, 208
	voice_keysplit dppt_voicegroup209, dppt_KeySplitTable20    @ clean guitar
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_spearpillarwind60, 255, 0, 255, 1
	voice_keysplit dppt_voicegroup210, dppt_KeySplitTable21    @ distortion guitar 1
	voice_keysplit dppt_voicegroup211, dppt_KeySplitTable22    @ power guitar
	voice_square_2_alt 60, 0, 2, 0, 7, 2, 0
	voice_keysplit dppt_voicegroup212, dppt_KeySplitTable23    @ upright bass 1
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_sting_bass_e1_16, 255, 251, 0, 208
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_pickbass_e1_16, 255, 251, 0, 208
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_fretlessbass_d1_16, 255, 0, 255, 196
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_slapbass_g1_16, 255, 0, 255, 222
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_slapbass_c1_16, 255, 0, 255, 216
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_synbass1_c2_16, 255, 1, 255, 196
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_synbass2_c1_16, 255, 0, 255, 222
	voice_keysplit dppt_voicegroup213, dppt_KeySplitTable24    @ violin
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_oct_g3_16, 255, 235, 255, 212
	voice_square_2_alt 60, 0, 2, 0, 7, 10, 0
	voice_directsound 60, 0, dppt_DirectSoundWaveData_sc88pro_wind, 37, 244, 155, 226
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_explosion, 37, 255, 0, 246
	voice_keysplit dppt_voicegroup214, dppt_KeySplitTable25    @ pizzicato
	voice_keysplit dppt_voicegroup215, dppt_KeySplitTable26    @ harp
	voice_keysplit dppt_voicegroup216, dppt_KeySplitTable27    @ timpani 1
	voice_keysplit dppt_voicegroup217, dppt_KeySplitTable28    @ strings
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_octlow_cs2_16, 255, 200, 255, 196
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_octlowbra_b2_16, 255, 200, 255, 226
	voice_keysplit dppt_voicegroup218, dppt_KeySplitTable27    @ timpani 2
	voice_square_2_alt 60, 0, 2, 0, 7, 8, 2
	voice_directsound 60, 0, dppt_DirectSoundWaveData_sc88pro_square_wave, 255, 250, 0, 171 @ shift up by 1 octave
	voice_directsound 60, 0, dppt_DirectSoundWaveData_sc88pro_bubbles, 254, 0, 255, 0
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_octhit_c2_16, 255, 200, 255, 222
	voice_keysplit dppt_voicegroup219, dppt_KeySplitTable29    @ trumpets 1
	voice_keysplit dppt_voicegroup220, dppt_KeySplitTable30    @ trombone
	voice_keysplit dppt_voicegroup221, dppt_KeySplitTable31    @ tuba
	voice_keysplit dppt_voicegroup222, dppt_KeySplitTable29    @ trumpets 2
	voice_keysplit dppt_voicegroup223, dppt_KeySplitTable9     @ french horns
	voice_keysplit dppt_voicegroup224, dppt_KeySplitTable32    @ distortion guitar 2
	voice_square_2_alt 60, 0, 1, 0, 6, 6, 2
	voice_square_2_alt 60, 0, 0, 0, 6, 6, 2
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_synbass_c1_16, 255, 1, 255, 216
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_altosax_c3_16, 255, 219, 252, 196
	voice_keysplit dppt_voicegroup225, dppt_KeySplitTable23    @ upright bass 2
	voice_square_2_alt 60, 0, 2, 0, 6, 6, 2
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_oboe_c3_16, 255, 243, 127, 216
	voice_noise_alt 60, 0, 0, 0, 3, 0, 1
	voice_square_2_alt 60, 0, 1, 1, 2, 6, 2
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_sy_clarinet_c3_16, 255, 243, 159, 216
	voice_square_2_alt 60, 0, 2, 0, 3, 6, 0
	voice_keysplit dppt_voicegroup226, dppt_KeySplitTable33    @ flute
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_woodpat_c4_16, 100, 247, 78, 136
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_basschoir36, 255, 200, 255, 171
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_tenorchoir48, 255, 200, 255, 171
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_sopranochoir60, 255, 200, 255, 171

	.align 2
.global dppt_voicegroup192
dppt_voicegroup192: @ 
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_whistle_c5_16, 255, 247, 78, 196
	voice_programmable_wave_alt 60, 0, dppt_ProgrammableWaveData_sq25half, 1, 2, 6, 2   @ triple up of 070
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_orchhitmajor60, 255, 200, 255, 171
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_orchhitminor60, 255, 200, 255, 171
	voice_programmable_wave_alt 60, 0, dppt_ProgrammableWaveData_sq50half, 0, 7, 9, 1   @ triple up of 042 / 052
	voice_square_1_alt 60, 0, 0, 2, 0, 7, 9, 1      @ double up of 042 / 052
	voice_square_1_alt 60, 0, 0, 0, 0, 6, 6, 2       @ double up of 063
	voice_programmable_wave_alt 60, 0, dppt_ProgrammableWaveData_sq50oct, 0, 7, 2, 0   @ double up of 031 (oct lower)
	voice_programmable_wave_alt 60, 0, dppt_ProgrammableWaveData_sq50half, 0, 7, 2, 0   @ double up of 031
	voice_programmable_wave_alt 60, 0, dppt_ProgrammableWaveData_sq50oct, 0, 6, 6, 2   @ double up of 067 (oct lower)
	voice_square_1_alt 60, 0, 0, 2, 0, 7, 2, 0       @ double up of 031
	voice_square_1 60, 0, 0, 2, 0, 0, 15, 0
	voice_square_1 60, 0, 0, 2, 0, 0, 15, 0
	voice_square_1 60, 0, 0, 2, 0, 0, 15, 0
	voice_square_1 60, 0, 0, 2, 0, 0, 15, 0
	voice_square_1 60, 0, 0, 2, 0, 0, 15, 0
	voice_square_1 60, 0, 0, 2, 0, 0, 15, 0
	voice_square_1 60, 0, 0, 2, 0, 0, 15, 0
	voice_square_1 60, 0, 0, 2, 0, 0, 15, 0
	voice_square_1 60, 0, 0, 2, 0, 0, 15, 0
	voice_square_1 60, 0, 0, 2, 0, 0, 15, 0
	voice_square_1 60, 0, 0, 2, 0, 0, 15, 0
	voice_square_1 60, 0, 0, 2, 0, 0, 15, 0
	voice_square_1 60, 0, 0, 2, 0, 0, 15, 0
	voice_square_1 60, 0, 0, 2, 0, 0, 15, 0
	voice_square_1 60, 0, 0, 2, 0, 0, 15, 0
	voice_keysplit dppt_voicegroup227, dppt_KeySplitTable25    @ music box (platinum only)
	voice_keysplit dppt_voicegroup228, dppt_KeySplitTable34    @ banjo
	voice_directsound 60, 64, dppt_DirectSoundWaveData_dp_sne1_roop, 255, 255, 191, 1
	voice_directsound 60, 64, dppt_DirectSoundWaveData_dp_handclup1, 255, 0, 227, 1
	voice_directsound 60, 64, dppt_DirectSoundWaveData_dp_sne2_loop, 255, 255, 191, 1
	voice_directsound 48, 64, dppt_DirectSoundWaveData_dp_reverscyn_16, 2, 0, 255, 0
	voice_directsound 60, 64, dppt_DirectSoundWaveData_dp_bass2, 255, 0, 227, 1
	voice_directsound 60, 64, dppt_DirectSoundWaveData_dp_bassdr1, 255, 0, 227, 1
	voice_directsound 60, 64, dppt_DirectSoundWaveData_dp_808snare_16, 255, 220, 0, 2
	voice_directsound 60, 64, dppt_DirectSoundWaveData_dp_bassdr2_16, 255, 0, 255, 0
	voice_directsound 60, 64, dppt_DirectSoundWaveData_dp_bassdr1_16, 255, 0, 255, 171
	voice_directsound 61, 58, dppt_DirectSoundWaveData_dp_rim1_roop, 255, 220, 0, 0
	voice_directsound 60, 64, dppt_DirectSoundWaveData_dp_oct_snare_16, 255, 0, 255, 0
	voice_directsound 60, 70, dppt_DirectSoundWaveData_dp_053clap, 255, 0, 227, 1
	voice_directsound 60, 64, dppt_DirectSoundWaveData_dp_093snare, 255, 226, 127, 0
	voice_directsound 29, 30, dppt_DirectSoundWaveData_dp_tom1_16, 255, 0, 255, 1
	voice_directsound 60, 80, dppt_DirectSoundWaveData_dp_closed_hihat_16, 255, 0, 227, 1
	voice_directsound 34, 40, dppt_DirectSoundWaveData_dp_tom1_16, 255, 0, 255, 1
	voice_directsound 60, 80, dppt_DirectSoundWaveData_dp_pedalhight, 255, 0, 235, 0
	voice_directsound 41, 50, dppt_DirectSoundWaveData_dp_tom1_16, 255, 0, 255, 1
	voice_directsound 60, 80, dppt_DirectSoundWaveData_dp_open_hihat_16, 255, 241, 0, 0
	voice_directsound 47, 100, dppt_DirectSoundWaveData_dp_tom1_16, 255, 0, 255, 1
	voice_directsound 53, 107, dppt_DirectSoundWaveData_dp_tom1_16, 255, 0, 255, 1
	voice_directsound 57, 64, dppt_DirectSoundWaveData_dp_cymbal1_16, 255, 246, 0, 214
	voice_directsound 55, 117, dppt_DirectSoundWaveData_dp_tom1_16, 255, 0, 255, 0
	voice_directsound 58, 30, dppt_DirectSoundWaveData_dp_ridecynbal, 255, 250, 0, 216
	voice_directsound 59, 20, dppt_DirectSoundWaveData_dp_china_cynbal, 255, 250, 0, 226
	voice_directsound 60, 30, dppt_DirectSoundWaveData_dp_ridecap, 255, 250, 0, 232
	voice_directsound 60, 58, dppt_DirectSoundWaveData_dp_tambourine_16, 255, 0, 255, 1
	voice_directsound 60, 84, dppt_DirectSoundWaveData_trinity_cymbal_crash, 255, 250, 0, 226
	voice_directsound 60, 110, dppt_DirectSoundWaveData_dp_cawbell_16, 255, 0, 255, 176
	voice_directsound 60, 36, dppt_DirectSoundWaveData_dp_cymbal1_16, 255, 250, 0, 216
	voice_directsound 61, 102, dppt_DirectSoundWaveData_dp_cymbal1_16, 255, 250, 0, 216
	voice_directsound 60, 86, dppt_DirectSoundWaveData_dp_ridecynbal, 255, 250, 0, 216
	voice_directsound 60, 90, dppt_DirectSoundWaveData_dp_016bongo, 255, 0, 255, 176
	voice_directsound 57, 90, dppt_DirectSoundWaveData_dp_016bongo, 255, 0, 255, 176

	.align 2
.global dppt_voicegroup193
dppt_voicegroup193: @ 
	voice_directsound 60, 20, dppt_DirectSoundWaveData_dp_mute_conga_16, 255, 0, 255, 176
	voice_directsound 60, 24, dppt_DirectSoundWaveData_dp_060conga, 255, 0, 255, 176
	voice_directsound 57, 26, dppt_DirectSoundWaveData_dp_060conga, 255, 0, 255, 176
	voice_directsound 60, 26, dppt_DirectSoundWaveData_dp_africa_dr_16, 255, 0, 255, 176
	voice_directsound 60, 101, dppt_DirectSoundWaveData_dp_africa_dr_16, 255, 0, 255, 176
	voice_directsound 60, 26, dppt_DirectSoundWaveData_dp_cabassa_16, 255, 243, 127, 176
	voice_directsound 60, 100, dppt_DirectSoundWaveData_dp_mute_conga_16, 255, 0, 255, 176
	voice_directsound 60, 98, dppt_DirectSoundWaveData_dp_060conga, 255, 0, 255, 176
	voice_directsound 63, 102, dppt_DirectSoundWaveData_dp_060conga, 255, 0, 255, 176
	voice_directsound 60, 25, dppt_DirectSoundWaveData_dp_india_per_16, 255, 0, 255, 0
	voice_directsound 60, 112, dppt_DirectSoundWaveData_dp_dragon_dr_16, 255, 0, 255, 0
	voice_directsound 57, 100, dppt_DirectSoundWaveData_dp_dragon_dr_16, 255, 0, 255, 0
	voice_directsound 55, 34, dppt_DirectSoundWaveData_dp_dragon_dr_16, 255, 0, 255, 0
	voice_directsound 52, 22, dppt_DirectSoundWaveData_dp_dragon_dr_16, 255, 0, 255, 0
	voice_directsound 59, 34, dppt_DirectSoundWaveData_dp_woodblock_16, 255, 0, 255, 176
	voice_directsound 56, 90, dppt_DirectSoundWaveData_dp_woodblock_16, 255, 0, 255, 176
	voice_directsound 54, 20, dppt_DirectSoundWaveData_dp_woodblock_16, 255, 0, 255, 0
	voice_directsound 60, 107, dppt_DirectSoundWaveData_dp_woodblock_16, 255, 0, 255, 0
	voice_directsound 60, 44, dppt_DirectSoundWaveData_dp_triangle_16, 255, 200, 0, 0
	voice_directsound 60, 44, dppt_DirectSoundWaveData_dp_triangle_16, 255, 249, 0, 196
	voice_directsound 60, 90, dppt_DirectSoundWaveData_dp_sheiker, 255, 243, 111, 16
	voice_directsound 60, 94, dppt_DirectSoundWaveData_dp_062sleigh, 255, 0, 255, 226
	voice_directsound 70, 26, dppt_DirectSoundWaveData_dp_africa_dr_16, 255, 0, 255, 176
	voice_directsound 54, 101, dppt_DirectSoundWaveData_dp_africa_dr_16, 255, 0, 255, 176
	voice_directsound 65, 101, dppt_DirectSoundWaveData_dp_africa_dr_16, 255, 0, 255, 176
	voice_directsound 60, 20, dppt_DirectSoundWaveData_dp_castanet_22, 255, 0, 255, 176
	voice_directsound 60, 20, dppt_DirectSoundWaveData_dp_kaaroop_16, 255, 255, 191, 238
	voice_directsound 48, 64, dppt_DirectSoundWaveData_dp_reverscyn_16, 2, 0, 255, 0
	voice_directsound 60, 64, dppt_DirectSoundWaveData_dp_bassdr2_16, 255, 0, 255, 0
	voice_directsound 60, 64, dppt_DirectSoundWaveData_dp_bassdr1_16, 255, 0, 255, 176
	voice_directsound 60, 64, dppt_DirectSoundWaveData_dp_oct_snare_16, 255, 0, 255, 0
	voice_directsound 60, 70, dppt_DirectSoundWaveData_dp_053clap, 255, 0, 227, 1
	voice_directsound 60, 64, dppt_DirectSoundWaveData_dp_093snare, 255, 228, 127, 0
	voice_directsound 60, 64, dppt_DirectSoundWaveData_dp_bassdr1, 255, 0, 227, 1
	voice_directsound 60, 58, dppt_DirectSoundWaveData_dp_808snare_16, 255, 222, 0, 16
	voice_directsound 60, 64, dppt_DirectSoundWaveData_dp_bass2, 255, 0, 227, 1
	voice_directsound 60, 64, dppt_DirectSoundWaveData_dp_bassdr1, 255, 0, 227, 1
	voice_directsound 60, 64, dppt_DirectSoundWaveData_dp_rim1_roop, 255, 255, 191, 0
	voice_directsound 60, 64, dppt_DirectSoundWaveData_dp_sne1_roop, 255, 255, 191, 1
	voice_directsound 60, 64, dppt_DirectSoundWaveData_dp_handclup1, 255, 0, 227, 1
	voice_directsound 60, 64, dppt_DirectSoundWaveData_dp_sne2_loop, 255, 255, 191, 1
	voice_directsound 48, 30, dppt_DirectSoundWaveData_dp_tom_16, 255, 0, 255, 1
	voice_directsound 60, 82, dppt_DirectSoundWaveData_dp_closehight_16, 255, 0, 227, 1
	voice_directsound 53, 40, dppt_DirectSoundWaveData_dp_tom_16, 255, 0, 255, 1
	voice_directsound 60, 82, dppt_DirectSoundWaveData_dp_pedalhight, 255, 0, 227, 1
	voice_directsound 60, 50, dppt_DirectSoundWaveData_dp_tom_16, 255, 0, 255, 1
	voice_directsound 60, 82, dppt_DirectSoundWaveData_dp_openhight, 254, 235, 0, 1
	voice_directsound 66, 90, dppt_DirectSoundWaveData_dp_tom_16, 255, 0, 255, 1
	voice_directsound 72, 100, dppt_DirectSoundWaveData_dp_tom_16, 255, 0, 255, 1
	voice_directsound 57, 64, dppt_DirectSoundWaveData_dp_cymbal1_16, 255, 247, 0, 216
	voice_directsound 74, 110, dppt_DirectSoundWaveData_dp_tom_16, 255, 0, 255, 0
	voice_directsound 58, 30, dppt_DirectSoundWaveData_dp_ridecynbal, 255, 250, 0, 216

	.align 2
.global dppt_voicegroup194
dppt_voicegroup194: @ 
	voice_directsound 59, 20, dppt_DirectSoundWaveData_dp_china_cynbal, 255, 250, 0, 226
	voice_directsound 60, 30, dppt_DirectSoundWaveData_dp_ridecap, 255, 250, 0, 232
	voice_directsound 60, 58, dppt_DirectSoundWaveData_dp_tambourine_16, 255, 0, 255, 1
	voice_directsound 58, 84, dppt_DirectSoundWaveData_trinity_cymbal_crash, 255, 250, 0, 226
	voice_directsound 60, 110, dppt_DirectSoundWaveData_dp_cawbell_16, 255, 0, 255, 176
	voice_directsound 60, 36, dppt_DirectSoundWaveData_dp_cymbal1_16, 255, 250, 0, 216
	voice_directsound 61, 102, dppt_DirectSoundWaveData_dp_cymbal1_16, 255, 250, 0, 216
	voice_directsound 60, 86, dppt_DirectSoundWaveData_dp_ridecynbal, 255, 250, 0, 216
	voice_directsound 60, 90, dppt_DirectSoundWaveData_dp_016bongo, 255, 0, 255, 176
	voice_directsound 57, 90, dppt_DirectSoundWaveData_dp_016bongo, 255, 0, 255, 176
	voice_directsound 60, 20, dppt_DirectSoundWaveData_dp_mute_conga_16, 255, 0, 255, 176
	voice_directsound 60, 24, dppt_DirectSoundWaveData_dp_060conga, 255, 0, 255, 176
	voice_directsound 57, 26, dppt_DirectSoundWaveData_dp_060conga, 255, 0, 255, 176
	voice_directsound 60, 26, dppt_DirectSoundWaveData_dp_africa_dr_16, 255, 0, 255, 176
	voice_directsound 60, 101, dppt_DirectSoundWaveData_dp_africa_dr_16, 255, 0, 255, 176
	voice_directsound 60, 26, dppt_DirectSoundWaveData_dp_cabassa_16, 255, 243, 127, 176
	voice_directsound 60, 100, dppt_DirectSoundWaveData_dp_mute_conga_16, 255, 0, 255, 176
	voice_directsound 60, 98, dppt_DirectSoundWaveData_dp_060conga, 255, 0, 255, 176
	voice_directsound 63, 102, dppt_DirectSoundWaveData_dp_060conga, 255, 0, 255, 176
	voice_directsound 60, 25, dppt_DirectSoundWaveData_dp_india_per_16, 255, 0, 255, 0
	voice_directsound 60, 112, dppt_DirectSoundWaveData_dp_dragon_dr_16, 255, 0, 255, 0
	voice_directsound 57, 100, dppt_DirectSoundWaveData_dp_dragon_dr_16, 255, 0, 255, 0
	voice_directsound 55, 34, dppt_DirectSoundWaveData_dp_dragon_dr_16, 255, 0, 255, 0
	voice_directsound 52, 22, dppt_DirectSoundWaveData_dp_dragon_dr_16, 255, 0, 255, 0
	voice_directsound 59, 34, dppt_DirectSoundWaveData_dp_woodblock_16, 255, 0, 255, 176
	voice_directsound 56, 90, dppt_DirectSoundWaveData_dp_woodblock_16, 255, 0, 255, 176
	voice_directsound 57, 90, dppt_DirectSoundWaveData_dp_woodblock_16, 255, 0, 255, 176
	voice_directsound 58, 90, dppt_DirectSoundWaveData_dp_woodblock_16, 255, 0, 255, 176
	voice_directsound 60, 44, dppt_DirectSoundWaveData_dp_triangle_16, 255, 200, 0, 0
	voice_directsound 60, 44, dppt_DirectSoundWaveData_dp_triangle_16, 255, 249, 0, 196
	voice_directsound 60, 90, dppt_DirectSoundWaveData_dp_sheiker, 255, 243, 111, 16
	voice_directsound 60, 94, dppt_DirectSoundWaveData_dp_062sleigh, 255, 0, 255, 226
	voice_directsound 61, 94, dppt_DirectSoundWaveData_dp_062sleigh, 255, 0, 255, 226
	voice_directsound 62, 94, dppt_DirectSoundWaveData_dp_062sleigh, 255, 0, 255, 226
	voice_directsound 63, 94, dppt_DirectSoundWaveData_dp_062sleigh, 255, 0, 255, 226
	voice_directsound 60, 94, dppt_DirectSoundWaveData_dp_castanet_22, 255, 0, 255, 176
	voice_directsound 60, 64, dppt_DirectSoundWaveData_dp_synthkick, 255, 0, 255, 171
	voice_directsound 61, 64, dppt_DirectSoundWaveData_dp_synthkick, 255, 0, 255, 171
	voice_directsound 60, 64, dppt_DirectSoundWaveData_dp_synthsnare, 255, 0, 255, 0

	.align 2
.global dppt_voicegroup195
dppt_voicegroup195: @ 
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_sty_piano_g1_16, 255, 249, 0, 226
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_sty_piano_c2_16, 255, 249, 0, 226
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_sty_piano_c3_16, 255, 249, 0, 208
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_sty_piano_g3_16, 255, 249, 0, 208
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_sty_piano_c4_16, 255, 248, 0, 208
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_sty_piano_f4_16, 255, 247, 0, 208
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_sty_piano_c5_16, 255, 247, 0, 208
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_sty_piano_c6_16, 255, 247, 0, 208

	.align 2
.global dppt_voicegroup196
dppt_voicegroup196: @ 
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_sty_piano_c0_16, 255, 249, 0, 229
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_sty_piano_c1_16, 255, 249, 0, 226

	.align 2
.global dppt_voicegroup197
dppt_voicegroup197: @ 
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_el_pia_c3_22, 255, 243, 0, 1
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_el_pia_c4_22, 255, 243, 0, 1

	.align 2
.global dppt_voicegroup198
dppt_voicegroup198: @ 
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_el_pia2_c3_22, 255, 249, 0, 208
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_el_pia2_c4_22, 255, 249, 0, 208

	.align 2
.global dppt_voicegroup199
dppt_voicegroup199: @ 
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_clavi_c1_16, 255, 249, 0, 0
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_clavi_c2_16, 255, 249, 0, 0
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_clavi_c3_16, 255, 249, 0, 0

	.align 2
.global dppt_voicegroup200
dppt_voicegroup200: @ 
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_vibra_c1_16, 255, 247, 0, 196
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_vibra_c2_16, 255, 247, 0, 196
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_vibra_c3_16, 255, 247, 0, 208
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_vibra_c4_16, 255, 247, 0, 208
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_vibra_c5_16, 255, 247, 0, 208
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_vibra_c6_16, 255, 247, 0, 208

	.align 2
.global dppt_voicegroup201
dppt_voicegroup201: @ 
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_marin_c3_16, 255, 247, 0, 216
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_marin_c4_16, 255, 247, 0, 216
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_marin_c5_16, 255, 247, 0, 216

	.align 2
.global dppt_voicegroup202
dppt_voicegroup202: @ 
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_xylphone_c2_16, 255, 249, 25, 196
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_xylphone_c3_16, 255, 249, 25, 196
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_xylphone_c4_16, 255, 249, 57, 196
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_xylphone_c5_16, 255, 249, 57, 196
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_xylphone_c6_16, 255, 247, 25, 196

	.align 2
.global dppt_voicegroup203
dppt_voicegroup203: @ 
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_tub_bell_c3_16, 255, 249, 0, 226
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_tub_bell_c4_16, 255, 249, 0, 226
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_tub_bell_c5_16, 255, 249, 0, 226
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_tub_bell_c6_16, 255, 249, 0, 226

	.align 2
.global dppt_voicegroup204
dppt_voicegroup204: @ 
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_trinitypiano36, 255, 249, 0, 226
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_trinitypiano48, 255, 249, 0, 208
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_trinitypiano60, 255, 249, 0, 208
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_trinitypiano72, 255, 248, 0, 208

	.align 2
.global dppt_voicegroup205
dppt_voicegroup205: @ 
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_org1_c2_16, 255, 0, 255, 208
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_org1_c3_16, 255, 200, 227, 208
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_org1_c4_16, 255, 0, 255, 208
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_org1_c5_16, 255, 0, 255, 208

	.align 2
.global dppt_voicegroup206
dppt_voicegroup206: @ 
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_org4_c3_16, 255, 0, 255, 208
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_org4_c4_16, 255, 0, 255, 208

	.align 2
.global dppt_voicegroup207
dppt_voicegroup207: @ 
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_accordion_c1_16, 255, 0, 255, 196
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_accordion_c2_16, 255, 0, 255, 196
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_accordion_c3_16, 100, 200, 217, 196
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_accordion_c4_16, 81, 200, 191, 196

	.align 2
.global dppt_voicegroup208
dppt_voicegroup208: @ 
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_acgt_e1_16, 255, 253, 127, 208
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_acgt_e2_16, 255, 253, 127, 208
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_acgt_e3_16, 255, 253, 127, 208
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_acgt_e4_16, 255, 253, 127, 208

	.align 2
.global dppt_voicegroup209
dppt_voicegroup209: @ 
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_clean_gt_c1_16, 255, 247, 0, 176
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_clean_gt_c2_16, 255, 247, 0, 176
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_clean_gt_c3_16, 255, 247, 0, 176

	.align 2
.global dppt_voicegroup210
dppt_voicegroup210: @ 
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_disgt_e1_16, 255, 253, 0, 0
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_disgt_c2_16, 255, 253, 0, 0
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_disgt_e3_16, 255, 253, 0, 0
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_disgt_e4_16, 255, 253, 0, 0
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_disgt_b4_16, 255, 253, 0, 0

	.align 2
.global dppt_voicegroup211
dppt_voicegroup211: @ 
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_power_gt_e1_16, 255, 251, 127, 0
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_power_gt_b1_16, 255, 251, 127, 0
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_power_gt_e2_16, 255, 251, 127, 0

	.align 2
.global dppt_voicegroup212
dppt_voicegroup212: @ 
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_woodbass_g1_16, 255, 251, 0, 196
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_woodbass_gs2_16, 255, 251, 0, 176
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_woodbass_d3_16, 255, 251, 0, 176

	.align 2
.global dppt_voicegroup213
dppt_voicegroup213: @ 
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_violin_c1_16, 100, 243, 255, 208
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_violin_c3_16, 100, 247, 255, 208
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_violin_c4_16, 67, 247, 118, 208
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_violin_c5_16, 45, 247, 78, 208

	.align 2
.global dppt_voicegroup214
dppt_voicegroup214: @ 
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_pic_g4_16, 255, 235, 159, 196
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_pic_g5_16, 255, 228, 159, 188

	.align 2
.global dppt_voicegroup215
dppt_voicegroup215: @ 
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_harp_c3_16, 255, 249, 0, 208
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_harp_c4_16, 255, 247, 0, 208
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_harp_c5_16, 255, 243, 0, 208
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_harp_c6_16, 255, 235, 0, 196

	.align 2
.global dppt_voicegroup216
dppt_voicegroup216: @ 
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_timpany_e_16, 255, 248, 0, 205
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_timpany_as_16, 255, 248, 0, 205

	.align 2
.global dppt_voicegroup217
dppt_voicegroup217: @ 
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_strings_c1_16, 255, 243, 227, 208
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_strings_c2_16, 255, 240, 191, 208
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_strings_c3_16, 135, 235, 159, 208
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_strings_c4_16, 135, 225, 127, 208

	.align 2
.global dppt_voicegroup218
dppt_voicegroup218: @ 
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_merotim_c2_16, 255, 250, 0, 212
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_merotim_c3_16, 255, 250, 0, 212

	.align 2
.global dppt_voicegroup219
dppt_voicegroup219: @ 
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_tp_cs3_16, 255, 243, 101, 208
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_tp_cs4_16, 255, 243, 101, 208
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_tp_b4_16, 255, 235, 101, 208

	.align 2
.global dppt_voicegroup220
dppt_voicegroup220: @ 
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_trombone_c2_16, 255, 243, 159, 208
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_trombone_c3_16, 255, 243, 159, 208
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_trombone_c4_16, 255, 243, 159, 208

	.align 2
.global dppt_voicegroup221
dppt_voicegroup221: @ 
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_tuba_c1_22, 255, 0, 252, 196
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_tuba_c2_22, 255, 0, 252, 196

	.align 2
.global dppt_voicegroup222
dppt_voicegroup222: @ 
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_tp_cs3_16, 255, 243, 191, 208
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_tp_cs4_16, 255, 243, 191, 208
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_tp_b4_16, 255, 235, 191, 208

	.align 2
.global dppt_voicegroup223
dppt_voicegroup223: @ 
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_f_horn_c2_16, 62, 219, 219, 208
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_f_horn_c4_16, 255, 219, 255, 208

	.align 2
.global dppt_voicegroup224
dppt_voicegroup224: @ 
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_dis_gt_c1_16, 255, 247, 255, 176
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_dis_gt_c2_16, 255, 247, 255, 176
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_dis_gt_c3_16, 255, 247, 255, 176
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_dis_gt_c4_16, 255, 247, 255, 176

	.align 2
.global dppt_voicegroup225
dppt_voicegroup225: @ 
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_woodbass_g1_16, 255, 0, 255, 196
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_woodbass_gs2_16, 255, 0, 255, 176
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_woodbass_d3_16, 255, 0, 255, 176

	.align 2
.global dppt_voicegroup226
dppt_voicegroup226: @ 
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_flute_c4_16, 255, 247, 159, 196
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_flute_c5_16, 255, 247, 127, 196
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_flute_c6_16, 255, 247, 71, 196

	.align 2
.global dppt_voicegroup227
dppt_voicegroup227: @ 
	voice_directsound 60, 0, dppt_DirectSoundWaveData_pl_musicbox62, 255, 250, 2, 236
	voice_directsound 60, 0, dppt_DirectSoundWaveData_pl_musicbox79, 255, 248, 2, 224

	.align 2
.global dppt_voicegroup228
dppt_voicegroup228: @ 
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_banjo48, 255, 243, 0, 208
	voice_directsound 60, 0, dppt_DirectSoundWaveData_dp_banjo60, 255, 243, 0, 208

