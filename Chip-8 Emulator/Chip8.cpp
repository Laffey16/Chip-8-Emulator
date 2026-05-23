#define _CRT_SECURE_NO_WARNINGS

#include "Chip8.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

void Chip8::Initialise()
{
	programCounter = 0x200;
	opcode = 0;
	indexRegister = 0;
	stackPointer = 0;

	// Clear memory, display, stack, registers, keys
	memset(memory, 0, sizeof(memory));
	memset(V, 0, sizeof(V));
	memset(gfx, 0, sizeof(gfx));
	memset(stack, 0, sizeof(stack));
	memset(key, 0, sizeof(key));

	// Load fontset into 0x050
	for (int i = 0; i < 80; ++i)
		memory[0x50 + i] = fontSet[i];

	delay_timer = 0;
	sound_timer = 0;
}

void Chip8::EmulateCycle()
{
	// Fetch opcode
	opcode = memory[programCounter] << 8 | memory[programCounter + 1];
	// printf("Fetched opcode: 0x%X\n", opcode);
	printf("PC: 0x%03X | OP: 0x%04X\n", programCounter, opcode);
	// Decode opcode (get only the first nibble) (0x reads binary as a hex code)
	switch (opcode & 0xF000)
	{
	case 0x0000:
		switch (opcode & 0x00FF)
		{
		case 0x00E0: // 00E0: Clear screen
			memset(gfx, 0, sizeof(gfx));
			drawFlag = true;
			programCounter += 2;
			break;
		case 0x00EE: // 00EE: Return from subroutine
			--stackPointer;
			programCounter = stack[stackPointer] + 2;
			break;
		}
		break;
	case 0xE000:
		switch (opcode & 0x00FF)
		{
		case 0x009E: // EX9E: Skip if key VX is pressed
			if (key[V[(opcode & 0x0F00) >> 8]] == 1)
				programCounter += 4;
			else
				programCounter += 2;
			break;
		case 0x00A1: // EXA1: Skip if key VX is NOT pressed
			if (key[V[(opcode & 0x0F00) >> 8]] != 1)
				programCounter += 4;
			else
				programCounter += 2;
			break;
		}
		break;
	case 0x6000: // 6XNN: Sets VX to NN
		V[(opcode & 0x0F00) >> 8] = opcode & 0x00FF;
		programCounter += 2;
		break;

	case 0xA000: // ANNN: Sets I to the address NNN
		// Execute opcode
		indexRegister = opcode & 0x0FFF;
		programCounter += 2;
		break;
	case 0xD000: // DXYN: Draws a sprite at coordinate (VX, VY) that has a width of 8 pixels and a height of N pixels:
		DebugRender();
		break;
	case 0x2000: // 2NNN: Calls subroutine at NNN
		stack[stackPointer] = programCounter;
		++stackPointer;
		programCounter = opcode & 0x0FFF;
		break;
	case 0x7000: // 7XNN: Adds NN to VX (carry flag is not changed)
		V[(opcode & 0x0F00) >> 8] += opcode & 0x00FF;
		programCounter += 2;
		break;
	case 0x3000: // 3XNN: Skips the next instruction if VX equals NN
		if (V[(opcode & 0x0F00) >> 8] == (opcode & 0x00FF))
			programCounter += 4;
		else
			programCounter += 2;
		break;
	case 0x1000: // 1NNN: Jumps to address NNN
		programCounter = opcode & 0x0FFF;
		break;
	case 0x4000: // 4XNN: Skips the next instruction if VX does not equal NN
		if (V[(opcode & 0x0F00) >> 8] != (opcode & 0x00FF))
			programCounter += 4;
		else
			programCounter += 2;
		break;
	case 0x8000:
		switch (opcode & 0x000F)
		{
		case 0x0000: // 8XY0: VX = VY
			V[(opcode & 0x0F00) >> 8] = V[(opcode & 0x00F0) >> 4];
			programCounter += 2;
			break;
		case 0x0001: // 8XY1: VX |= VY
			V[(opcode & 0x0F00) >> 8] |= V[(opcode & 0x00F0) >> 4];
			programCounter += 2;
			break;
		case 0x0002: // 8XY2: VX &= VY
			V[(opcode & 0x0F00) >> 8] &= V[(opcode & 0x00F0) >> 4];
			programCounter += 2;
			break;
		case 0x0003: // 8XY3: VX ^= VY
			V[(opcode & 0x0F00) >> 8] ^= V[(opcode & 0x00F0) >> 4];
			programCounter += 2;
			break;
		case 0x0004: // 8XY4: VX += VY (set VF on carry)
		{
			unsigned short x = (opcode & 0x0F00) >> 8;
			unsigned short y = (opcode & 0x00F0) >> 4;
			V[0xF] = (V[y] > (0xFF - V[x])) ? 1 : 0;
			V[x] += V[y];
			programCounter += 2;
			break;
		}
		case 0x0005: // 8XY5: VX -= VY (VF = NOT borrow)
		{
			unsigned short x = (opcode & 0x0F00) >> 8;
			unsigned short y = (opcode & 0x00F0) >> 4;
			V[0xF] = (V[x] >= V[y]) ? 1 : 0;
			V[x] -= V[y];
			programCounter += 2;
			break;
		}
		case 0x0006: // 8XY6: VX >>= 1 (VF = LSB before shift)
		{
			unsigned short x = (opcode & 0x0F00) >> 8;
			V[0xF] = V[x] & 0x1;
			V[x] >>= 1;
			programCounter += 2;
			break;
		}
		case 0x0007: // 8XY7: VX = VY - VX (VF = NOT borrow)
		{
			unsigned short x = (opcode & 0x0F00) >> 8;
			unsigned short y = (opcode & 0x00F0) >> 4;
			V[0xF] = (V[y] >= V[x]) ? 1 : 0;
			V[x] = V[y] - V[x];
			programCounter += 2;
			break;
		}
		case 0x000E: // 8XYE: VX <<= 1 (VF = MSB before shift)
		{
			unsigned short x = (opcode & 0x0F00) >> 8;
			V[0xF] = (V[x] >> 7) & 0x1;
			V[x] <<= 1;
			programCounter += 2;
			break;
		}
		}
		break;

	case 0xF000:
		switch (opcode & 0x00FF)
		{
		case 0x001E: // FX1E: I += VX
			indexRegister += V[(opcode & 0x0F00) >> 8];
			programCounter += 2;
			break;
		case 0x0029: // FX29: Set I to font sprite for VX
			indexRegister = V[(opcode & 0x0F00) >> 8] * 5 + 0x50;
			programCounter += 2;
			break;
		case 0x0033: // FX33: BCD of VX into I, I+1, I+2
		{
			unsigned char vx = V[(opcode & 0x0F00) >> 8];
			memory[indexRegister] = vx / 100;
			memory[indexRegister + 1] = (vx / 10) % 10;
			memory[indexRegister + 2] = vx % 10;
			programCounter += 2;
			break;
		}
		case 0x0007: // FX07: VX = delay_timer
			V[(opcode & 0x0F00) >> 8] = delay_timer;
			programCounter += 2;
			break;
		case 0x0015: // FX15: delay_timer = VX
			delay_timer = V[(opcode & 0x0F00) >> 8];
			programCounter += 2;
			break;
		case 0x0018: // FX18: sound_timer = VX
			sound_timer = V[(opcode & 0x0F00) >> 8];
			programCounter += 2;
			break;
		case 0x0065: // FX65: Load V0-VX from memory at I
		{
			unsigned short x = (opcode & 0x0F00) >> 8;
			for (int i = 0; i <= x; i++)
				V[i] = memory[indexRegister + i];
			programCounter += 2;
			break;
		}
		case 0x0055: // FX55: Store V0-VX in memory at I
		{
			unsigned short x = (opcode & 0x0F00) >> 8;
			for (int i = 0; i <= x; i++)
				memory[indexRegister + i] = V[i];
			programCounter += 2;
			break;
		}
		}
		break;
	case 0xC000: // CXNN: Sets VX to a random number and NN
		V[(opcode & 0x0F00) >> 8] = (rand() % 256) & (opcode & 0x00FF);
		programCounter += 2;
		break;
	case 0x9000: // 9XY0: Skips the next instruction if VX does not equal VY
		if (V[(opcode & 0x0F00) >> 8] != V[(opcode & 0x00F0) >> 4])
			programCounter += 4;
		else
			programCounter += 2;
		break;
	case 0x5000: // 5XY0: Skip if VX == VY
		if (V[(opcode & 0x0F00) >> 8] == V[(opcode & 0x00F0) >> 4])
			programCounter += 4;
		else
			programCounter += 2;
		break;
	case 0xB000: // BNNN: Jump to NNN + V0
		programCounter = (opcode & 0x0FFF) + V[0];
		break;

	default:
		printf("Unknown opcode: 0x%X\n", opcode);
	}

	// Update timers
	if (delay_timer > 0)
		--delay_timer;

	if (sound_timer > 0)
	{
		if (sound_timer == 1)
			printf("BEEP!\n");
		--sound_timer;
	}
}

void Chip8::LoadROM(const char *filename)
{
	FILE *rom = fopen(filename, "rb");
	if (!rom)
	{
		printf("Failed to open ROM: %s\n", filename);
		return;
	}

	// Get file size
	fseek(rom, 0, SEEK_END);
	long romSize = ftell(rom);
	rewind(rom);

	if (romSize > (4096 - 512))
	{
		printf("ROM too large (%ld bytes)\n", romSize);
		fclose(rom);
		return;
	}

	// Read directly into memory starting at 0x200
	fread(&memory[0x200], 1, romSize, rom);
	fclose(rom);

	printf("Loaded ROM: %s (%ld bytes)\n", filename, romSize);
}

void Chip8::DebugRender()
{
	unsigned short x = V[(opcode & 0x0F00) >> 8];
	unsigned short y = V[(opcode & 0x00F0) >> 4];
	unsigned short height = opcode & 0x000F;

	V[0xF] = 0;
	for (int row = 0; row < height; row++)
	{
		unsigned char spriteByte = memory[indexRegister + row];
		for (int col = 0; col < 8; col++)
		{
			if (spriteByte & (0x80 >> col))
			{
				int px = (x + col) % 64;
				int py = (y + row) % 32;
				int index = py * 64 + px;

				if (gfx[index] == 1)
					V[0xF] = 1;

				gfx[index] ^= 1;
			}
		}
	}
	drawFlag = true;
	programCounter += 2;
}