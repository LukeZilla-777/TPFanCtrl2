import unittest
import sys
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools'))
from warning_audit import collect, over_budget

class WarningAuditTest(unittest.TestCase):
    def test_duplicate_diagnostics_are_counted_once(self):
        line = r'D:\a\TPFanCtrl2\fancontrol\SystemTraySDK.cpp(169,16): warning C4996: deprecated [project.vcxproj]'
        self.assertEqual(len(collect([line, '  '+line])),1)
    def test_distinct_sites_and_codes_count(self):
        lines = [r'C:\src\fancontrol.cpp(447): warning C28159: timer',r'C:\src\fancontrol.cpp(474): warning C28159: timer',r'C:\src\SystemTraySDK.cpp(169): warning C4996: deprecated',r'C:\src\SystemTraySDK.cpp(169): warning C28159: deprecated']
        self.assertEqual(len(collect(lines)),4)
        self.assertFalse(over_budget(collect(lines)))
    def test_new_warning_is_detected_even_if_total_decreases(self):
        self.assertTrue(over_budget(collect(['other.cpp(4): warning C4100: unused'])))
    def test_excess_existing_diagnostics_are_detected(self):
        self.assertTrue(over_budget(collect([f'fancontrol.cpp({n}): warning C28159: timer' for n in range(4)])))
    def test_unexpected_non_source_warning_detected(self):
        self.assertTrue(over_budget(collect(['LINK : warning LNK4099: missing pdb'])))
    def test_clean_build(self):
        self.assertEqual(collect(['Build succeeded.', '0 Warning(s)', '0 Error(s)']),set())
        self.assertFalse(over_budget(set()))
if __name__ == '__main__': unittest.main()
