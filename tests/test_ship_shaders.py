"""The checks that keep a release from going out with missing or wrong compiled shaders (tools/ship_shaders.py,
tools/package.py): which shaders the code makes, what an export lacks, and that built-from.txt fits one exe, one
dxcompiler.dll and the shaders themselves. No build, game or graphics card needed.

Run: python tests/test_ship_shaders.py [-v]
"""
import sys
import tempfile
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent.parent / 'tools'))
import package  # noqa: E402
import ship_shaders  # noqa: E402


class ShipShaders(unittest.TestCase):
    def setUp(self):
        folder = tempfile.TemporaryDirectory(prefix='wkbai_shaders_')
        self.addCleanup(folder.cleanup)
        self.dir = Path(folder.name)

    def log(self, shaders):
        path = self.dir / 'export.log'
        path.write_text(''.join(f'Shader cache: exported "{name}" {entry}\n' for (name, entry), n in shaders.items() for _ in range(n)), encoding='utf-8')
        return path

    def test_expected(self):
        shaders = ship_shaders.expected_shaders()
        for key in (('Ray-traced shadows', 'PS'), ('Tree wind (shadows)', 'CSWind'), ('CSCull', 'CSCull'), ('FSR3 clear (uint)', 'CS_Uint'),
                    ('ffx_fsr3upscaler_accumulate_pass.hlsl (sharpen)', 'CS'), ('PS_Hdr', 'PS_Hdr')):
            self.assertEqual(shaders.get(key), 1, key)
        self.assertGreater(shaders['PS', 'PS'], 1)
        self.assertNotIn(('HS_Const', 'HS_Const'), shaders)

    def test_missing(self):
        shaders = ship_shaders.expected_shaders()
        total = sum(shaders.values())
        self.assertEqual(ship_shaders.missing_shaders(shaders, [self.log(shaders)], total), [])
        self.assertEqual(len(ship_shaders.missing_shaders(shaders, [self.log(shaders)], total - 1)), 1)
        for key in shaders:
            self.assertEqual(len(ship_shaders.missing_shaders(shaders, [self.log({**shaders, key: shaders[key] - 1})], total)), 1, key)

    def test_unreadable_source(self):
        source = self.dir / 'New.cpp'
        for text in ('device->CreateShader(sci, &s);', 'ShaderCache::CreateShader(device, sci, &s);',
                     'sci.Desc.Name = entry; ShaderCache::CreateShader(device, sci, &s);'):
            source.write_text(text, encoding='utf-8')
            with self.assertRaises(SystemExit, msg=text):
                ship_shaders.expected_shaders(self.dir)

    def test_stamp(self):
        (self.dir / 'shaders').mkdir()
        files = [self.dir / 'wkbai.exe', self.dir / 'dxcompiler.dll', self.dir / 'shaders' / 'a.wks', self.dir / 'shaders' / 'b.wks']
        for path in files:
            path.write_bytes(path.name.encode())
        stamp = package.shaders_stamp(files[0])
        self.assertEqual(package.shaders_stamp(files[0]), stamp)
        for path in files:
            path.write_bytes(b'another')
            self.assertNotEqual(package.shaders_stamp(files[0]), stamp, path.name)
            path.write_bytes(path.name.encode())
        files[3].unlink()
        self.assertNotEqual(package.shaders_stamp(files[0]), stamp, 'a shader deleted')


if __name__ == '__main__':
    unittest.main()
