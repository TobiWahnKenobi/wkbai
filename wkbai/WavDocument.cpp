// wkbre2 - WK Engine Reimplementation
// (C) 2021 AdrienTD
// Licensed under the GNU General Public License 3

#include "WavDocument.h"
#include <cassert>
#include <cstring>
#include "file.h"
#include "util/BinaryReader.h"

void WavDocument::read(BinaryReader& file)
{
	uint32_t riffTag = file.readUint32();
	assert(riffTag == 'FFIR');
	uint32_t riffSize = file.readUint32();
	uint32_t riffFormat = file.readUint32();
	assert(riffFormat == 'EVAW');
	uint32_t fmtTag = file.readUint32();
	assert(fmtTag == ' tmf');
	uint32_t fmtSize = file.readUint32();
	assert(fmtSize >= 0x10);
	formatTag = file.readUint16();
	//assert(formatTag == 1); // WAVE_FORMAT_PCM
	numChannels = file.readUint16();
	samplesPerSec = file.readUint32();
	avgBytesPerSec = file.readUint32();
	blockAlign = file.readUint16();
	pcmBitsPerSample = file.readUint16();
	file.seek(fmtSize - 0x10 + (fmtSize & 1));
	// the chunks before the samples skipped (a LIST of tags, a fact, a cue: other tools' files)
	uint32_t dataTag = file.readUint32();
	uint32_t dataSize = file.readUint32();
	while (dataTag != 'atad' && !file.over) {
		file.seek(dataSize + (dataSize & 1));
		dataTag = file.readUint32();
		dataSize = file.readUint32();
	}
	if (dataTag != 'atad' || file.over) { // (no samples: an empty sound)
		data.resize(0);
		return;
	}
	if (file.end && dataSize > (size_t)(file.end - file.pnt))
		dataSize = (uint32_t)(file.end - file.pnt);
	data.resize(dataSize);
	//file.read(data.data(), dataSize);
	memcpy(data.data(), file.pnt, dataSize);
}

//void WavDocument::write(File* file)
//{
//	file->writeUint32('FFIR');
//	file->writeUint32(12 + 16 + 8 + data.size());
//	file->writeUint32('EVAW');
//	file->writeUint32(' tmf');
//	file->writeUint32(0x10);
//	file->writeUint16(formatTag);
//	file->writeUint16(numChannels);
//	file->writeUint32(samplesPerSec);
//	file->writeUint32(avgBytesPerSec);
//	file->writeUint16(blockAlign);
//	file->writeUint16(pcmBitsPerSample);
//	file->writeUint32('atad');
//	file->writeUint32(data.size());
//	file->write(data.data(), data.size());
//}

static float SampleAt(const WavDocument* wav, const uint8_t* p)
{
	float fs = 0.0f;
	switch (wav->formatTag) {
	case 1:
		if (wav->pcmBitsPerSample == 8)
			fs = *(const uint8_t*)p / 128.0f - 1.0f;
		else if (wav->pcmBitsPerSample == 16) {
			int16_t v; memcpy(&v, p, 2);
			fs = v / 32768.0f;
		}
		break;
	case 3:
		if (wav->pcmBitsPerSample == 32) {
			float v; memcpy(&v, p, 4);
			fs = v;
		}
	}
	return fs;
}

float WavSampleReader::nextSample()
{
	const float fs = SampleAt(_wav, _pnt);
	_pnt += _wav->blockAlign;
	return fs;
}

float WavSampleReader::secondChannel()
{
	if (_wav->numChannels < 2 || _pnt - _wav->data.data() < (ptrdiff_t)_wav->blockAlign)
		return 0.0f;
	return SampleAt(_wav, _pnt - _wav->blockAlign + _wav->pcmBitsPerSample / 8);
}

bool WavSampleReader::available()
{
	return (size_t)(_pnt - _wav->data.data()) < _wav->data.size();
}